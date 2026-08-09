/*
 * Copyright (c) 2023, Texas Instruments Incorporated
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 *
 * *  Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 *
 * *  Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 *
 * *  Neither the name of Texas Instruments Incorporated nor the names of
 *    its contributors may be used to endorse or promote products derived
 *    from this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO,
 * THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR
 * PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR
 * CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL,
 * EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO,
 * PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS;
 * OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY,
 * WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR
 * OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE,
 * EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

/*
 *  ============ ti_msp_dl_config.c =============
 *  Configured MSPM0 DriverLib module definitions
 *
 *  DO NOT EDIT - This file is generated for the MSPM0G350X
 *  by the SysConfig tool.
 */

#include "ti_msp_dl_config.h"

DL_TimerA_backupConfig gPWM_LeftBackup;
DL_TimerG_backupConfig gPWM_RightBackup;
DL_TimerG_backupConfig gPWM_upBackup;
DL_TimerA_backupConfig gTIMER_tackBackup;
DL_UART_Main_backupConfig gUART_3Backup;

/*
 *  ======== SYSCFG_DL_init ========
 *  Perform any initialization needed before using any board APIs
 */
SYSCONFIG_WEAK void SYSCFG_DL_init(void)
{
    SYSCFG_DL_initPower();
    SYSCFG_DL_GPIO_init();
    /* Module-Specific Initializations*/
    SYSCFG_DL_SYSCTL_init();
    SYSCFG_DL_PWM_Left_init();
    SYSCFG_DL_PWM_Right_init();
    SYSCFG_DL_PWM_up_init();
    SYSCFG_DL_PWM_down_init();
    SYSCFG_DL_TIMER_Motor_init();
    SYSCFG_DL_TIMER_tack_init();
    SYSCFG_DL_UART_3_init();
    SYSCFG_DL_SYSTICK_init();
    /* Ensure backup structures have no valid state */
	gPWM_LeftBackup.backupRdy 	= false;
	gPWM_RightBackup.backupRdy 	= false;
	gPWM_upBackup.backupRdy 	= false;
	gTIMER_tackBackup.backupRdy 	= false;
	gUART_3Backup.backupRdy 	= false;

}
/*
 * User should take care to save and restore register configuration in application.
 * See Retention Configuration section for more details.
 */
SYSCONFIG_WEAK bool SYSCFG_DL_saveConfiguration(void)
{
    bool retStatus = true;

	retStatus &= DL_TimerA_saveConfiguration(PWM_Left_INST, &gPWM_LeftBackup);
	retStatus &= DL_TimerG_saveConfiguration(PWM_Right_INST, &gPWM_RightBackup);
	retStatus &= DL_TimerG_saveConfiguration(PWM_up_INST, &gPWM_upBackup);
	retStatus &= DL_TimerA_saveConfiguration(TIMER_tack_INST, &gTIMER_tackBackup);
	retStatus &= DL_UART_Main_saveConfiguration(UART_3_INST, &gUART_3Backup);

    return retStatus;
}


SYSCONFIG_WEAK bool SYSCFG_DL_restoreConfiguration(void)
{
    bool retStatus = true;

	retStatus &= DL_TimerA_restoreConfiguration(PWM_Left_INST, &gPWM_LeftBackup, false);
	retStatus &= DL_TimerG_restoreConfiguration(PWM_Right_INST, &gPWM_RightBackup, false);
	retStatus &= DL_TimerG_restoreConfiguration(PWM_up_INST, &gPWM_upBackup, false);
	retStatus &= DL_TimerA_restoreConfiguration(TIMER_tack_INST, &gTIMER_tackBackup, false);
	retStatus &= DL_UART_Main_restoreConfiguration(UART_3_INST, &gUART_3Backup);

    return retStatus;
}

SYSCONFIG_WEAK void SYSCFG_DL_initPower(void)
{
    DL_GPIO_reset(GPIOA);
    DL_GPIO_reset(GPIOB);
    DL_TimerA_reset(PWM_Left_INST);
    DL_TimerG_reset(PWM_Right_INST);
    DL_TimerG_reset(PWM_up_INST);
    DL_TimerG_reset(PWM_down_INST);
    DL_TimerG_reset(TIMER_Motor_INST);
    DL_TimerA_reset(TIMER_tack_INST);
    DL_UART_Main_reset(UART_3_INST);


    DL_GPIO_enablePower(GPIOA);
    DL_GPIO_enablePower(GPIOB);
    DL_TimerA_enablePower(PWM_Left_INST);
    DL_TimerG_enablePower(PWM_Right_INST);
    DL_TimerG_enablePower(PWM_up_INST);
    DL_TimerG_enablePower(PWM_down_INST);
    DL_TimerG_enablePower(TIMER_Motor_INST);
    DL_TimerA_enablePower(TIMER_tack_INST);
    DL_UART_Main_enablePower(UART_3_INST);

    delay_cycles(POWER_STARTUP_DELAY);
}

SYSCONFIG_WEAK void SYSCFG_DL_GPIO_init(void)
{

    DL_GPIO_initPeripheralOutputFunction(GPIO_PWM_Left_C0_IOMUX,GPIO_PWM_Left_C0_IOMUX_FUNC);
    DL_GPIO_enableOutput(GPIO_PWM_Left_C0_PORT, GPIO_PWM_Left_C0_PIN);
    DL_GPIO_initPeripheralOutputFunction(GPIO_PWM_Right_C0_IOMUX,GPIO_PWM_Right_C0_IOMUX_FUNC);
    DL_GPIO_enableOutput(GPIO_PWM_Right_C0_PORT, GPIO_PWM_Right_C0_PIN);
    DL_GPIO_initPeripheralOutputFunction(GPIO_PWM_up_C1_IOMUX,GPIO_PWM_up_C1_IOMUX_FUNC);
    DL_GPIO_enableOutput(GPIO_PWM_up_C1_PORT, GPIO_PWM_up_C1_PIN);
    DL_GPIO_initPeripheralOutputFunction(GPIO_PWM_down_C0_IOMUX,GPIO_PWM_down_C0_IOMUX_FUNC);
    DL_GPIO_enableOutput(GPIO_PWM_down_C0_PORT, GPIO_PWM_down_C0_PIN);

    DL_GPIO_initPeripheralOutputFunction(
        GPIO_UART_3_IOMUX_TX, GPIO_UART_3_IOMUX_TX_FUNC);
    DL_GPIO_initPeripheralInputFunction(
        GPIO_UART_3_IOMUX_RX, GPIO_UART_3_IOMUX_RX_FUNC);

    DL_GPIO_initDigitalInputFeatures(key2__3_IOMUX,
		 DL_GPIO_INVERSION_DISABLE, DL_GPIO_RESISTOR_PULL_UP,
		 DL_GPIO_HYSTERESIS_DISABLE, DL_GPIO_WAKEUP_DISABLE);

    DL_GPIO_initDigitalOutput(laser_PIN_0_IOMUX);

    DL_GPIO_initDigitalOutput(OLED_SCL_IOMUX);

    DL_GPIO_initDigitalOutput(OLED_SDA_IOMUX);

    DL_GPIO_initDigitalOutput(Motor_Left_AIN1_IOMUX);

    DL_GPIO_initDigitalOutput(Motor_Left_AIN2_IOMUX);

    DL_GPIO_initDigitalOutput(Motor_Right_BIN1_IOMUX);

    DL_GPIO_initDigitalOutput(Motor_Right_BIN2_IOMUX);

    DL_GPIO_initDigitalInput(Encoder_Left_E1A_IOMUX);

    DL_GPIO_initDigitalInput(Encoder_Left_E1B_IOMUX);

    DL_GPIO_initDigitalInput(Encoder_Right_E2A_IOMUX);

    DL_GPIO_initDigitalInput(Encoder_Right_E2B_IOMUX);

    DL_GPIO_initDigitalInputFeatures(key__1_IOMUX,
		 DL_GPIO_INVERSION_DISABLE, DL_GPIO_RESISTOR_PULL_UP,
		 DL_GPIO_HYSTERESIS_DISABLE, DL_GPIO_WAKEUP_DISABLE);

    DL_GPIO_initDigitalInputFeatures(key__2_IOMUX,
		 DL_GPIO_INVERSION_DISABLE, DL_GPIO_RESISTOR_PULL_UP,
		 DL_GPIO_HYSTERESIS_DISABLE, DL_GPIO_WAKEUP_DISABLE);

    DL_GPIO_initDigitalInput(tracking_Left1_IOMUX);

    DL_GPIO_initDigitalInput(tracking_Left4_IOMUX);

    DL_GPIO_initDigitalInput(tracking_Right3_IOMUX);

    DL_GPIO_initDigitalInput(tracking_Right1_IOMUX);

    DL_GPIO_initDigitalInput(tracking_Right4_IOMUX);

    DL_GPIO_initDigitalInput(tracking_Right2_IOMUX);

    DL_GPIO_initDigitalInput(tracking_Left3_IOMUX);

    DL_GPIO_initDigitalInput(tracking_Left2_IOMUX);

    DL_GPIO_initDigitalOutput(DIR_A_IOMUX);

    DL_GPIO_initDigitalOutput(DIR_B_IOMUX);

    DL_GPIO_clearPins(GPIOA, OLED_SCL_PIN |
		OLED_SDA_PIN |
		Motor_Left_AIN1_PIN |
		Motor_Left_AIN2_PIN |
		Motor_Right_BIN1_PIN |
		Motor_Right_BIN2_PIN |
		DIR_A_PIN |
		DIR_B_PIN);
    DL_GPIO_enableOutput(GPIOA, OLED_SCL_PIN |
		OLED_SDA_PIN |
		Motor_Left_AIN1_PIN |
		Motor_Left_AIN2_PIN |
		Motor_Right_BIN1_PIN |
		Motor_Right_BIN2_PIN |
		DIR_A_PIN |
		DIR_B_PIN);
    DL_GPIO_setUpperPinsPolarity(GPIOA, DL_GPIO_PIN_24_EDGE_RISE_FALL |
		DL_GPIO_PIN_17_EDGE_RISE_FALL |
		DL_GPIO_PIN_28_EDGE_FALL |
		DL_GPIO_PIN_31_EDGE_FALL);
    DL_GPIO_clearInterruptStatus(GPIOA, Encoder_Left_E1A_PIN |
		Encoder_Left_E1B_PIN |
		key__1_PIN |
		key__2_PIN);
    DL_GPIO_enableInterrupt(GPIOA, Encoder_Left_E1A_PIN |
		Encoder_Left_E1B_PIN |
		key__1_PIN |
		key__2_PIN);
    DL_GPIO_setPins(GPIOB, laser_PIN_0_PIN);
    DL_GPIO_enableOutput(GPIOB, laser_PIN_0_PIN);
    DL_GPIO_setLowerPinsPolarity(GPIOB, DL_GPIO_PIN_0_EDGE_RISE_FALL |
		DL_GPIO_PIN_6_EDGE_RISE_FALL);
    DL_GPIO_setUpperPinsPolarity(GPIOB, DL_GPIO_PIN_21_EDGE_FALL);
    DL_GPIO_clearInterruptStatus(GPIOB, key2__3_PIN |
		Encoder_Right_E2A_PIN |
		Encoder_Right_E2B_PIN);
    DL_GPIO_enableInterrupt(GPIOB, key2__3_PIN |
		Encoder_Right_E2A_PIN |
		Encoder_Right_E2B_PIN);

}



SYSCONFIG_WEAK void SYSCFG_DL_SYSCTL_init(void)
{

	//Low Power Mode is configured to be SLEEP0
    DL_SYSCTL_setBORThreshold(DL_SYSCTL_BOR_THRESHOLD_LEVEL_0);

    DL_SYSCTL_setSYSOSCFreq(DL_SYSCTL_SYSOSC_FREQ_BASE);
	/* Set default configuration */
	DL_SYSCTL_disableHFXT();
	DL_SYSCTL_disableSYSPLL();
    DL_SYSCTL_enableMFCLK();
    /* INT_GROUP1 Priority */
    NVIC_SetPriority(GPIOA_INT_IRQn, 1);

}


/*
 * Timer clock configuration to be sourced by  / 4 (8000000 Hz)
 * timerClkFreq = (timerClkSrc / (timerClkDivRatio * (timerClkPrescale + 1)))
 *   8000000 Hz = 8000000 Hz / (4 * (0 + 1))
 */
static const DL_TimerA_ClockConfig gPWM_LeftClockConfig = {
    .clockSel = DL_TIMER_CLOCK_BUSCLK,
    .divideRatio = DL_TIMER_CLOCK_DIVIDE_4,
    .prescale = 0U
};

static const DL_TimerA_PWMConfig gPWM_LeftConfig = {
    .pwmMode = DL_TIMER_PWM_MODE_EDGE_ALIGN_UP,
    .period = 800,
    .isTimerWithFourCC = false,
    .startTimer = DL_TIMER_START,
};

SYSCONFIG_WEAK void SYSCFG_DL_PWM_Left_init(void) {

    DL_TimerA_setClockConfig(
        PWM_Left_INST, (DL_TimerA_ClockConfig *) &gPWM_LeftClockConfig);

    DL_TimerA_initPWMMode(
        PWM_Left_INST, (DL_TimerA_PWMConfig *) &gPWM_LeftConfig);

    DL_TimerA_setCaptureCompareValue(PWM_Left_INST, 0, DL_TIMER_CC_0_INDEX);
    DL_TimerA_setCaptureCompareOutCtl(PWM_Left_INST, DL_TIMER_CC_OCTL_INIT_VAL_LOW,
		DL_TIMER_CC_OCTL_INV_OUT_DISABLED, DL_TIMER_CC_OCTL_SRC_FUNCVAL,
		DL_TIMERA_CAPTURE_COMPARE_0_INDEX);

    DL_TimerA_setCaptCompUpdateMethod(PWM_Left_INST, DL_TIMER_CC_UPDATE_METHOD_IMMEDIATE, DL_TIMERA_CAPTURE_COMPARE_0_INDEX);

    DL_TimerA_enableClock(PWM_Left_INST);


    
    DL_TimerA_setCCPDirection(PWM_Left_INST , DL_TIMER_CC0_OUTPUT );

}
/*
 * Timer clock configuration to be sourced by  / 4 (8000000 Hz)
 * timerClkFreq = (timerClkSrc / (timerClkDivRatio * (timerClkPrescale + 1)))
 *   8000000 Hz = 8000000 Hz / (4 * (0 + 1))
 */
static const DL_TimerG_ClockConfig gPWM_RightClockConfig = {
    .clockSel = DL_TIMER_CLOCK_BUSCLK,
    .divideRatio = DL_TIMER_CLOCK_DIVIDE_4,
    .prescale = 0U
};

static const DL_TimerG_PWMConfig gPWM_RightConfig = {
    .pwmMode = DL_TIMER_PWM_MODE_EDGE_ALIGN_UP,
    .period = 800,
    .startTimer = DL_TIMER_START,
};

SYSCONFIG_WEAK void SYSCFG_DL_PWM_Right_init(void) {

    DL_TimerG_setClockConfig(
        PWM_Right_INST, (DL_TimerG_ClockConfig *) &gPWM_RightClockConfig);

    DL_TimerG_initPWMMode(
        PWM_Right_INST, (DL_TimerG_PWMConfig *) &gPWM_RightConfig);

    DL_TimerG_setCaptureCompareValue(PWM_Right_INST, 0, DL_TIMER_CC_0_INDEX);
    DL_TimerG_setCaptureCompareOutCtl(PWM_Right_INST, DL_TIMER_CC_OCTL_INIT_VAL_LOW,
		DL_TIMER_CC_OCTL_INV_OUT_DISABLED, DL_TIMER_CC_OCTL_SRC_FUNCVAL,
		DL_TIMERG_CAPTURE_COMPARE_0_INDEX);

    DL_TimerG_setCaptCompUpdateMethod(PWM_Right_INST, DL_TIMER_CC_UPDATE_METHOD_IMMEDIATE, DL_TIMERG_CAPTURE_COMPARE_0_INDEX);

    DL_TimerG_enableClock(PWM_Right_INST);


    
    DL_TimerG_setCCPDirection(PWM_Right_INST , DL_TIMER_CC0_OUTPUT );

}
/*
 * Timer clock configuration to be sourced by  / 4 (8000000 Hz)
 * timerClkFreq = (timerClkSrc / (timerClkDivRatio * (timerClkPrescale + 1)))
 *   8000000 Hz = 8000000 Hz / (4 * (0 + 1))
 */
static const DL_TimerG_ClockConfig gPWM_upClockConfig = {
    .clockSel = DL_TIMER_CLOCK_BUSCLK,
    .divideRatio = DL_TIMER_CLOCK_DIVIDE_4,
    .prescale = 0U
};

static const DL_TimerG_PWMConfig gPWM_upConfig = {
    .pwmMode = DL_TIMER_PWM_MODE_EDGE_ALIGN_UP,
    .period = 800,
    .startTimer = DL_TIMER_START,
};

SYSCONFIG_WEAK void SYSCFG_DL_PWM_up_init(void) {

    DL_TimerG_setClockConfig(
        PWM_up_INST, (DL_TimerG_ClockConfig *) &gPWM_upClockConfig);

    DL_TimerG_initPWMMode(
        PWM_up_INST, (DL_TimerG_PWMConfig *) &gPWM_upConfig);

    DL_TimerG_setCaptureCompareValue(PWM_up_INST, 0, DL_TIMER_CC_1_INDEX);
    DL_TimerG_setCaptureCompareOutCtl(PWM_up_INST, DL_TIMER_CC_OCTL_INIT_VAL_LOW,
		DL_TIMER_CC_OCTL_INV_OUT_DISABLED, DL_TIMER_CC_OCTL_SRC_FUNCVAL,
		DL_TIMERG_CAPTURE_COMPARE_1_INDEX);

    DL_TimerG_setCaptCompUpdateMethod(PWM_up_INST, DL_TIMER_CC_UPDATE_METHOD_IMMEDIATE, DL_TIMERG_CAPTURE_COMPARE_1_INDEX);

    DL_TimerG_enableClock(PWM_up_INST);


    
    DL_TimerG_setCCPDirection(PWM_up_INST , DL_TIMER_CC1_OUTPUT );

}
/*
 * Timer clock configuration to be sourced by  / 4 (8000000 Hz)
 * timerClkFreq = (timerClkSrc / (timerClkDivRatio * (timerClkPrescale + 1)))
 *   8000000 Hz = 8000000 Hz / (4 * (0 + 1))
 */
static const DL_TimerG_ClockConfig gPWM_downClockConfig = {
    .clockSel = DL_TIMER_CLOCK_BUSCLK,
    .divideRatio = DL_TIMER_CLOCK_DIVIDE_4,
    .prescale = 0U
};

static const DL_TimerG_PWMConfig gPWM_downConfig = {
    .pwmMode = DL_TIMER_PWM_MODE_EDGE_ALIGN_UP,
    .period = 800,
    .startTimer = DL_TIMER_START,
};

SYSCONFIG_WEAK void SYSCFG_DL_PWM_down_init(void) {

    DL_TimerG_setClockConfig(
        PWM_down_INST, (DL_TimerG_ClockConfig *) &gPWM_downClockConfig);

    DL_TimerG_initPWMMode(
        PWM_down_INST, (DL_TimerG_PWMConfig *) &gPWM_downConfig);

    DL_TimerG_setCaptureCompareValue(PWM_down_INST, 0, DL_TIMER_CC_0_INDEX);
    DL_TimerG_setCaptureCompareOutCtl(PWM_down_INST, DL_TIMER_CC_OCTL_INIT_VAL_LOW,
		DL_TIMER_CC_OCTL_INV_OUT_DISABLED, DL_TIMER_CC_OCTL_SRC_FUNCVAL,
		DL_TIMERG_CAPTURE_COMPARE_0_INDEX);

    DL_TimerG_setCaptCompUpdateMethod(PWM_down_INST, DL_TIMER_CC_UPDATE_METHOD_IMMEDIATE, DL_TIMERG_CAPTURE_COMPARE_0_INDEX);

    DL_TimerG_enableClock(PWM_down_INST);


    
    DL_TimerG_setCCPDirection(PWM_down_INST , DL_TIMER_CC0_OUTPUT );

}



/*
 * Timer clock configuration to be sourced by BUSCLK /  (4000000 Hz)
 * timerClkFreq = (timerClkSrc / (timerClkDivRatio * (timerClkPrescale + 1)))
 *   400000 Hz = 4000000 Hz / (8 * (9 + 1))
 */
static const DL_TimerG_ClockConfig gTIMER_MotorClockConfig = {
    .clockSel    = DL_TIMER_CLOCK_BUSCLK,
    .divideRatio = DL_TIMER_CLOCK_DIVIDE_8,
    .prescale    = 9U,
};

/*
 * Timer load value (where the counter starts from) is calculated as (timerPeriod * timerClockFreq) - 1
 * TIMER_Motor_INST_LOAD_VALUE = (20ms * 400000 Hz) - 1
 */
static const DL_TimerG_TimerConfig gTIMER_MotorTimerConfig = {
    .period     = TIMER_Motor_INST_LOAD_VALUE,
    .timerMode  = DL_TIMER_TIMER_MODE_PERIODIC_UP,
    .startTimer = DL_TIMER_START,
};

SYSCONFIG_WEAK void SYSCFG_DL_TIMER_Motor_init(void) {

    DL_TimerG_setClockConfig(TIMER_Motor_INST,
        (DL_TimerG_ClockConfig *) &gTIMER_MotorClockConfig);

    DL_TimerG_initTimerMode(TIMER_Motor_INST,
        (DL_TimerG_TimerConfig *) &gTIMER_MotorTimerConfig);
    DL_TimerG_enableInterrupt(TIMER_Motor_INST , DL_TIMERG_INTERRUPT_ZERO_EVENT);
	NVIC_SetPriority(TIMER_Motor_INST_INT_IRQN, 1);
    DL_TimerG_enableClock(TIMER_Motor_INST);




}

/*
 * Timer clock configuration to be sourced by BUSCLK /  (4000000 Hz)
 * timerClkFreq = (timerClkSrc / (timerClkDivRatio * (timerClkPrescale + 1)))
 *   400000 Hz = 4000000 Hz / (8 * (9 + 1))
 */
static const DL_TimerA_ClockConfig gTIMER_tackClockConfig = {
    .clockSel    = DL_TIMER_CLOCK_BUSCLK,
    .divideRatio = DL_TIMER_CLOCK_DIVIDE_8,
    .prescale    = 9U,
};

/*
 * Timer load value (where the counter starts from) is calculated as (timerPeriod * timerClockFreq) - 1
 * TIMER_tack_INST_LOAD_VALUE = (20ms * 400000 Hz) - 1
 */
static const DL_TimerA_TimerConfig gTIMER_tackTimerConfig = {
    .period     = TIMER_tack_INST_LOAD_VALUE,
    .timerMode  = DL_TIMER_TIMER_MODE_PERIODIC_UP,
    .startTimer = DL_TIMER_START,
};

SYSCONFIG_WEAK void SYSCFG_DL_TIMER_tack_init(void) {

    DL_TimerA_setClockConfig(TIMER_tack_INST,
        (DL_TimerA_ClockConfig *) &gTIMER_tackClockConfig);

    DL_TimerA_initTimerMode(TIMER_tack_INST,
        (DL_TimerA_TimerConfig *) &gTIMER_tackTimerConfig);
    DL_TimerA_enableInterrupt(TIMER_tack_INST , DL_TIMERA_INTERRUPT_ZERO_EVENT);
	NVIC_SetPriority(TIMER_tack_INST_INT_IRQN, 1);
    DL_TimerA_enableClock(TIMER_tack_INST);




}



static const DL_UART_Main_ClockConfig gUART_3ClockConfig = {
    .clockSel    = DL_UART_MAIN_CLOCK_MFCLK,
    .divideRatio = DL_UART_MAIN_CLOCK_DIVIDE_RATIO_1
};

static const DL_UART_Main_Config gUART_3Config = {
    .mode        = DL_UART_MAIN_MODE_NORMAL,
    .direction   = DL_UART_MAIN_DIRECTION_TX_RX,
    .flowControl = DL_UART_MAIN_FLOW_CONTROL_NONE,
    .parity      = DL_UART_MAIN_PARITY_NONE,
    .wordLength  = DL_UART_MAIN_WORD_LENGTH_8_BITS,
    .stopBits    = DL_UART_MAIN_STOP_BITS_ONE
};

SYSCONFIG_WEAK void SYSCFG_DL_UART_3_init(void)
{
    DL_UART_Main_setClockConfig(UART_3_INST, (DL_UART_Main_ClockConfig *) &gUART_3ClockConfig);

    DL_UART_Main_init(UART_3_INST, (DL_UART_Main_Config *) &gUART_3Config);
    /*
     * Configure baud rate by setting oversampling and baud rate divisors.
     *  Target baud rate: 115200
     *  Actual baud rate: 115107.91
     */
    DL_UART_Main_setOversampling(UART_3_INST, DL_UART_OVERSAMPLING_RATE_16X);
    DL_UART_Main_setBaudRateDivisor(UART_3_INST, UART_3_IBRD_4_MHZ_115200_BAUD, UART_3_FBRD_4_MHZ_115200_BAUD);


    /* Configure Interrupts */
    DL_UART_Main_enableInterrupt(UART_3_INST,
                                 DL_UART_MAIN_INTERRUPT_RX);
    /* Setting the Interrupt Priority */
    NVIC_SetPriority(UART_3_INST_INT_IRQN, 0);


    DL_UART_Main_enable(UART_3_INST);
}

SYSCONFIG_WEAK void SYSCFG_DL_SYSTICK_init(void)
{
    /* Initialize the period to 1.00 μs */
    DL_SYSTICK_init(32);
    /* Enable the SysTick and start counting */
    DL_SYSTICK_enable();
}

