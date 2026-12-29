#pragma once
#include <driver/i2s_std.h>
#include <driver/gpio.h>
#include <atomic>

// 1600 left-channel samples at 16 kHz. No audio leaves the worker.
struct SoundEnergy {
  int64_t total=0,squares=0;
  unsigned n=0;
  void sample(int32_t value){
    total+=value;squares+=int64_t(value)*value;++n;
  }
  double power()const{
    if(!n)return 0;
    const double mean=double(total)/n;
    return double(squares)/n-mean*mean;
  }
};

// Only the task session is read without lockPwm. Odd numbers enable capture.
// A session change discards partial measurements and any late I2S reads.
std::atomic<uint32_t> micSession{0};
struct SoundMeter {
  SoundWindow window{};
  unsigned status=0,level=0;
  uint32_t last=0;
  bool pending=false;
  void invalidate(unsigned code){
    status=code;level=0;pending=false;window.reset();
  }
  void enable(bool on,bool restart=false){
    uint32_t key=micSession.load();
    if(on!=bool(key&1U) || (on&&restart)){
      invalidate(on?3:0);
      micSession.store(((key+2U)&~1U) | unsigned(on));
    }
  }
  void publish(uint32_t now,unsigned value,const Rules &r){
    if(status==1 && now-last>250)invalidate(3);
    status=1;level=value;last=now;
    if(window.add(level>=unsigned(r.x[THRESH]),r.x[SOUND_WINDOW],r.x[WAIT_MODE]))pending=true;
  }
  bool takeEvent(uint32_t now){
    if(status==1 && int32_t(now-last)>250)invalidate(3);
    bool event=pending;pending=false;return event;
  }
} sound;

void micReport(uint32_t session,unsigned status,unsigned level=0){
  xSemaphoreTake(lockPwm,portMAX_DELAY);
  if(session==micSession.load()){
    if(status==1)sound.publish(millis(),level,rules);
    else sound.invalidate(status);
  }
  xSemaphoreGive(lockPwm);
}

void micWorker(void*){
  i2s_chan_handle_t rx=nullptr;
  int32_t buf[400]{};
  uint32_t warm=0,session=0,lastRead=0;
  SoundEnergy energy{};
  for(;;){
    const uint32_t key=micSession.load();
    if(key!=session){
      session=key;energy={};lastRead=0;
      if(rx){i2s_channel_disable(rx);i2s_del_channel(rx);rx=nullptr;}
    }
    if(!(session&1U)){vTaskDelay(pdMS_TO_TICKS(100));continue;}
    if(!rx){
      i2s_chan_config_t setup=I2S_CHANNEL_DEFAULT_CONFIG(I2S_NUM_0,I2S_ROLE_MASTER);
      setup.dma_desc_num=4;setup.dma_frame_num=200;
      i2s_std_config_t c{};
      c.clk_cfg=I2S_STD_CLK_DEFAULT_CONFIG(16000);
      c.slot_cfg=I2S_STD_PHILIPS_SLOT_DEFAULT_CONFIG(I2S_DATA_BIT_WIDTH_32BIT,I2S_SLOT_MODE_STEREO);
      c.gpio_cfg.mclk=I2S_GPIO_UNUSED;
      c.gpio_cfg.bclk=GPIO_NUM_3;c.gpio_cfg.ws=GPIO_NUM_4;
      c.gpio_cfg.din=GPIO_NUM_5;c.gpio_cfg.dout=I2S_GPIO_UNUSED;
      if(i2s_new_channel(&setup,nullptr,&rx)!=ESP_OK ||
         i2s_channel_init_std_mode(rx,&c)!=ESP_OK || i2s_channel_enable(rx)!=ESP_OK){
        if(rx){i2s_del_channel(rx);rx=nullptr;}
        micReport(session,2);vTaskDelay(pdMS_TO_TICKS(2500));continue;
      }
      gpio_set_pull_mode(GPIO_NUM_5,GPIO_PULLDOWN_ONLY);
      warm=lastRead=millis();energy={};micReport(session,3);
    }
    size_t read=0;
    esp_err_t err=i2s_channel_read(rx,buf,sizeof(buf),&read,150);
    const uint32_t now=millis();
    if(err!=ESP_OK||read!=sizeof(buf)||now-lastRead>60){
      micReport(session,2);i2s_channel_disable(rx);i2s_del_channel(rx);rx=nullptr;
      energy={};memset(buf,0,sizeof(buf));vTaskDelay(pdMS_TO_TICKS(500));continue;
    }
    lastRead=now;
    if(now-warm>=450){
      for(int i=0;i<400;i+=2)energy.sample(buf[i]>>8);
    }
    memset(buf,0,sizeof(buf));
    if(energy.n<1600)continue;
    const double power=energy.power();energy={};
    if(power<1){micReport(session,3);continue;}
    const int level=lround(90+10*log10(power/70368744177664.0));
    micReport(session,1,unsigned(constrain(level,0,90)));
  }
}
