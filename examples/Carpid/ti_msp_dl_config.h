/*
 * Copyright (c) 2023, Texas Instruments Incorporated - http://www.ti.com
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
 *  ============ ti_msp_dl_config.h =============
 *  Configured MSPM0 DriverLib module declarations
 *
 *  DO NOT EDIT - This file is generated for the MSPM0G350X
 *  by the SysConfig tool.
 */
#ifndef ti_msp_dl_config_h
#define ti_msp_dl_config_h

#define CONFIG_MSPM0G350X

#if defined(__ti_version__) || defined(__TI_COMPILER_VERSION__)
#define SYSCONFIG_WEAK __attribute__((weak))
#elif defined(__IAR_SYSTEMS_ICC__)
#define SYSCONFIG_WEAK __weak
#elif defined(__GNUC__)
#define SYSCONFIG_WEAK __attribute__((weak))
#endif

#include <ti/devices/msp/msp.h>
#include <ti/driverlib/driverlib.h>
#include <ti/driverlib/m0p/dl_core.h>

#ifdef __cplusplus
extern "C" {
#endif

/*
 *  ======== SYSCFG_DL_init ========
 *  Perform all required MSP DL initialization
 *
 *  This function should be called once at a point before any use of
 *  MSP DL.
 */


/* clang-format off */

#define POWER_STARTUP_DELAY                                                (16)



#define CPUCLK_FREQ                                                     32000000



/* Defines for PWM_Left */
#define PWM_Left_INST                                                      TIMA1
#define PWM_Left_INST_IRQHandler                                TIMA1_IRQHandler
#define PWM_Left_INST_INT_IRQN                                  (TIMA1_INT_IRQn)
#define PWM_Left_INST_CLK_FREQ                                           8000000
/* GPIO defines for channel 0 */
#define GPIO_PWM_Left_C0_PORT                                              GPIOB
#define GPIO_PWM_Left_C0_PIN                                      DL_GPIO_PIN_17
#define GPIO_PWM_Left_C0_IOMUX                                   (IOMUX_PINCM43)
#define GPIO_PWM_Left_C0_IOMUX_FUNC                  IOMUX_PINCM43_PF_TIMA1_CCP0
#define GPIO_PWM_Left_C0_IDX                                 DL_TIMER_CC_0_INDEX

/* Defines for PWM_Right */
#define PWM_Right_INST                                                     TIMG7
#define PWM_Right_INST_IRQHandler                               TIMG7_IRQHandler
#define PWM_Right_INST_INT_IRQN                                 (TIMG7_INT_IRQn)
#define PWM_Right_INST_CLK_FREQ                                          8000000
/* GPIO defines for channel 0 */
#define GPIO_PWM_Right_C0_PORT                                             GPIOB
#define GPIO_PWM_Right_C0_PIN                                     DL_GPIO_PIN_15
#define GPIO_PWM_Right_C0_IOMUX                                  (IOMUX_PINCM32)
#define GPIO_PWM_Right_C0_IOMUX_FUNC                 IOMUX_PINCM32_PF_TIMG7_CCP0
#define GPIO_PWM_Right_C0_IDX                                DL_TIMER_CC_0_INDEX

/* Defines for PWM_up */
#define PWM_up_INST                                                        TIMG6
#define PWM_up_INST_IRQHandler                                  TIMG6_IRQHandler
#define PWM_up_INST_INT_IRQN                                    (TIMG6_INT_IRQn)
#define PWM_up_INST_CLK_FREQ                                             8000000
/* GPIO defines for channel 1 */
#define GPIO_PWM_up_C1_PORT                                                GPIOB
#define GPIO_PWM_up_C1_PIN                                         DL_GPIO_PIN_3
#define GPIO_PWM_up_C1_IOMUX                                     (IOMUX_PINCM16)
#define GPIO_PWM_up_C1_IOMUX_FUNC                    IOMUX_PINCM16_PF_TIMG6_CCP1
#define GPIO_PWM_up_C1_IDX                                   DL_TIMER_CC_1_INDEX

/* Defines for PWM_down */
#define PWM_down_INST                                                     TIMG12
#define PWM_down_INST_IRQHandler                               TIMG12_IRQHandler
#define PWM_down_INST_INT_IRQN                                 (TIMG12_INT_IRQn)
#define PWM_down_INST_CLK_FREQ                                           8000000
/* GPIO defines for channel 0 */
#define GPIO_PWM_down_C0_PORT                                              GPIOB
#define GPIO_PWM_down_C0_PIN                                      DL_GPIO_PIN_20
#define GPIO_PWM_down_C0_IOMUX                                   (IOMUX_PINCM48)
#define GPIO_PWM_down_C0_IOMUX_FUNC                 IOMUX_PINCM48_PF_TIMG12_CCP0
#define GPIO_PWM_down_C0_IDX                                 DL_TIMER_CC_0_INDEX



/* Defines for TIMER_Motor */
#define TIMER_Motor_INST                                                 (TIMG0)
#define TIMER_Motor_INST_IRQHandler                             TIMG0_IRQHandler
#define TIMER_Motor_INST_INT_IRQN                               (TIMG0_INT_IRQn)
#define TIMER_Motor_INST_LOAD_VALUE                                      (7999U)
/* Defines for TIMER_tack */
#define TIMER_tack_INST                                                  (TIMA0)
#define TIMER_tack_INST_IRQHandler                              TIMA0_IRQHandler
#define TIMER_tack_INST_INT_IRQN                                (TIMA0_INT_IRQn)
#define TIMER_tack_INST_LOAD_VALUE                                       (7999U)



/* Defines for UART_3 */
#define UART_3_INST                                                        UART3
#define UART_3_INST_IRQHandler                                  UART3_IRQHandler
#define UART_3_INST_INT_IRQN                                      UART3_INT_IRQn
#define GPIO_UART_3_RX_PORT                                                GPIOA
#define GPIO_UART_3_TX_PORT                                                GPIOA
#define GPIO_UART_3_RX_PIN                                        DL_GPIO_PIN_13
#define GPIO_UART_3_TX_PIN                                        DL_GPIO_PIN_14
#define GPIO_UART_3_IOMUX_RX                                     (IOMUX_PINCM35)
#define GPIO_UART_3_IOMUX_TX                                     (IOMUX_PINCM36)
#define GPIO_UART_3_IOMUX_RX_FUNC                      IOMUX_PINCM35_PF_UART3_RX
#define GPIO_UART_3_IOMUX_TX_FUNC                      IOMUX_PINCM36_PF_UART3_TX
#define UART_3_BAUD_RATE                                                (115200)
#define UART_3_IBRD_4_MHZ_115200_BAUD                                        (2)
#define UART_3_FBRD_4_MHZ_115200_BAUD                                       (11)





/* Port definition for Pin Group key2 */
#define key2_PORT                                                        (GPIOB)

/* Defines for _3: GPIOB.21 with pinCMx 49 on package pin 20 */
// groups represented: ["Encoder_Right","key2"]
// pins affected: ["E2A","E2B","_3"]
#define GPIO_MULTIPLE_GPIOB_INT_IRQN                            (GPIOB_INT_IRQn)
#define GPIO_MULTIPLE_GPIOB_INT_IIDX            (DL_INTERRUPT_GROUP1_IIDX_GPIOB)
#define key2__3_IIDX                                        (DL_GPIO_IIDX_DIO21)
#define key2__3_PIN                                             (DL_GPIO_PIN_21)
#define key2__3_IOMUX                                            (IOMUX_PINCM49)
/* Port definition for Pin Group laser */
#define laser_PORT                                                       (GPIOB)

/* Defines for PIN_0: GPIOB.16 with pinCMx 33 on package pin 4 */
#define laser_PIN_0_PIN                                         (DL_GPIO_PIN_16)
#define laser_PIN_0_IOMUX                                        (IOMUX_PINCM33)
/* Port definition for Pin Group OLED */
#define OLED_PORT                                                        (GPIOA)

/* Defines for SCL: GPIOA.0 with pinCMx 1 on package pin 33 */
#define OLED_SCL_PIN                                             (DL_GPIO_PIN_0)
#define OLED_SCL_IOMUX                                            (IOMUX_PINCM1)
/* Defines for SDA: GPIOA.1 with pinCMx 2 on package pin 34 */
#define OLED_SDA_PIN                                             (DL_GPIO_PIN_1)
#define OLED_SDA_IOMUX                                            (IOMUX_PINCM2)
/* Port definition for Pin Group Motor */
#define Motor_PORT                                                       (GPIOA)

/* Defines for Left_AIN1: GPIOA.12 with pinCMx 34 on package pin 5 */
#define Motor_Left_AIN1_PIN                                     (DL_GPIO_PIN_12)
#define Motor_Left_AIN1_IOMUX                                    (IOMUX_PINCM34)
/* Defines for Left_AIN2: GPIOA.22 with pinCMx 47 on package pin 18 */
#define Motor_Left_AIN2_PIN                                     (DL_GPIO_PIN_22)
#define Motor_Left_AIN2_IOMUX                                    (IOMUX_PINCM47)
/* Defines for Right_BIN1: GPIOA.15 with pinCMx 37 on package pin 8 */
#define Motor_Right_BIN1_PIN                                    (DL_GPIO_PIN_15)
#define Motor_Right_BIN1_IOMUX                                   (IOMUX_PINCM37)
/* Defines for Right_BIN2: GPIOA.18 with pinCMx 40 on package pin 11 */
#define Motor_Right_BIN2_PIN                                    (DL_GPIO_PIN_18)
#define Motor_Right_BIN2_IOMUX                                   (IOMUX_PINCM40)
/* Port definition for Pin Group Encoder_Left */
#define Encoder_Left_PORT                                                (GPIOA)

/* Defines for E1A: GPIOA.24 with pinCMx 54 on package pin 25 */
// groups represented: ["key","Encoder_Left"]
// pins affected: ["_1","_2","E1A","E1B"]
#define GPIO_MULTIPLE_GPIOA_INT_IRQN                            (GPIOA_INT_IRQn)
#define GPIO_MULTIPLE_GPIOA_INT_IIDX            (DL_INTERRUPT_GROUP1_IIDX_GPIOA)
#define Encoder_Left_E1A_IIDX                               (DL_GPIO_IIDX_DIO24)
#define Encoder_Left_E1A_PIN                                    (DL_GPIO_PIN_24)
#define Encoder_Left_E1A_IOMUX                                   (IOMUX_PINCM54)
/* Defines for E1B: GPIOA.17 with pinCMx 39 on package pin 10 */
#define Encoder_Left_E1B_IIDX                               (DL_GPIO_IIDX_DIO17)
#define Encoder_Left_E1B_PIN                                    (DL_GPIO_PIN_17)
#define Encoder_Left_E1B_IOMUX                                   (IOMUX_PINCM39)
/* Port definition for Pin Group Encoder_Right */
#define Encoder_Right_PORT                                               (GPIOB)

/* Defines for E2A: GPIOB.0 with pinCMx 12 on package pin 47 */
#define Encoder_Right_E2A_IIDX                               (DL_GPIO_IIDX_DIO0)
#define Encoder_Right_E2A_PIN                                    (DL_GPIO_PIN_0)
#define Encoder_Right_E2A_IOMUX                                  (IOMUX_PINCM12)
/* Defines for E2B: GPIOB.6 with pinCMx 23 on package pin 58 */
#define Encoder_Right_E2B_IIDX                               (DL_GPIO_IIDX_DIO6)
#define Encoder_Right_E2B_PIN                                    (DL_GPIO_PIN_6)
#define Encoder_Right_E2B_IOMUX                                  (IOMUX_PINCM23)
/* Port definition for Pin Group key */
#define key_PORT                                                         (GPIOA)

/* Defines for _1: GPIOA.28 with pinCMx 3 on package pin 35 */
#define key__1_IIDX                                         (DL_GPIO_IIDX_DIO28)
#define key__1_PIN                                              (DL_GPIO_PIN_28)
#define key__1_IOMUX                                              (IOMUX_PINCM3)
/* Defines for _2: GPIOA.31 with pinCMx 6 on package pin 39 */
#define key__2_IIDX                                         (DL_GPIO_IIDX_DIO31)
#define key__2_PIN                                              (DL_GPIO_PIN_31)
#define key__2_IOMUX                                              (IOMUX_PINCM6)
/* Port definition for Pin Group tracking */
#define tracking_PORT                                                    (GPIOB)

/* Defines for Left1: GPIOB.13 with pinCMx 30 on package pin 1 */
#define tracking_Left1_PIN                                      (DL_GPIO_PIN_13)
#define tracking_Left1_IOMUX                                     (IOMUX_PINCM30)
/* Defines for Left4: GPIOB.4 with pinCMx 17 on package pin 52 */
#define tracking_Left4_PIN                                       (DL_GPIO_PIN_4)
#define tracking_Left4_IOMUX                                     (IOMUX_PINCM17)
/* Defines for Right3: GPIOB.9 with pinCMx 26 on package pin 61 */
#define tracking_Right3_PIN                                      (DL_GPIO_PIN_9)
#define tracking_Right3_IOMUX                                    (IOMUX_PINCM26)
/* Defines for Right1: GPIOB.8 with pinCMx 25 on package pin 60 */
#define tracking_Right1_PIN                                      (DL_GPIO_PIN_8)
#define tracking_Right1_IOMUX                                    (IOMUX_PINCM25)
/* Defines for Right4: GPIOB.2 with pinCMx 15 on package pin 50 */
#define tracking_Right4_PIN                                      (DL_GPIO_PIN_2)
#define tracking_Right4_IOMUX                                    (IOMUX_PINCM15)
/* Defines for Right2: GPIOB.24 with pinCMx 52 on package pin 23 */
#define tracking_Right2_PIN                                     (DL_GPIO_PIN_24)
#define tracking_Right2_IOMUX                                    (IOMUX_PINCM52)
/* Defines for Left3: GPIOB.1 with pinCMx 13 on package pin 48 */
#define tracking_Left3_PIN                                       (DL_GPIO_PIN_1)
#define tracking_Left3_IOMUX                                     (IOMUX_PINCM13)
/* Defines for Left2: GPIOB.12 with pinCMx 29 on package pin 64 */
#define tracking_Left2_PIN                                      (DL_GPIO_PIN_12)
#define tracking_Left2_IOMUX                                     (IOMUX_PINCM29)
/* Port definition for Pin Group DIR */
#define DIR_PORT                                                         (GPIOA)

/* Defines for A: GPIOA.8 with pinCMx 19 on package pin 54 */
#define DIR_A_PIN                                                (DL_GPIO_PIN_8)
#define DIR_A_IOMUX                                              (IOMUX_PINCM19)
/* Defines for B: GPIOA.27 with pinCMx 60 on package pin 31 */
#define DIR_B_PIN                                               (DL_GPIO_PIN_27)
#define DIR_B_IOMUX                                              (IOMUX_PINCM60)



/* clang-format on */

void SYSCFG_DL_init(void);
void SYSCFG_DL_initPower(void);
void SYSCFG_DL_GPIO_init(void);
void SYSCFG_DL_SYSCTL_init(void);
void SYSCFG_DL_PWM_Left_init(void);
void SYSCFG_DL_PWM_Right_init(void);
void SYSCFG_DL_PWM_up_init(void);
void SYSCFG_DL_PWM_down_init(void);
void SYSCFG_DL_TIMER_Motor_init(void);
void SYSCFG_DL_TIMER_tack_init(void);
void SYSCFG_DL_UART_3_init(void);

void SYSCFG_DL_SYSTICK_init(void);

bool SYSCFG_DL_saveConfiguration(void);
bool SYSCFG_DL_restoreConfiguration(void);

#ifdef __cplusplus
}
#endif

#endif /* ti_msp_dl_config_h */
