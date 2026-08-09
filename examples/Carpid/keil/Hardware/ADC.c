#include "ADC.h"

volatile bool gCheckADC;        //ADC采集成功标志位

//读取ADC的数据
unsigned int adc_getValue(void)
{
        unsigned int gAdcResult = 0;

        //软件触发ADC开始转换
        DL_ADC12_startConversion(ADC_VOLTAGE_INST);
        //如果当前状态为正在转换中则等待转换结束
        while (false == gCheckADC) {
            __WFE();
        }
        //获取数据
        gAdcResult = DL_ADC12_getMemResult(ADC_VOLTAGE_INST, ADC_VOLTAGE_ADCMEM_ADC_CH0);

        //清除标志位
        gCheckADC = false;

        return gAdcResult;
}

