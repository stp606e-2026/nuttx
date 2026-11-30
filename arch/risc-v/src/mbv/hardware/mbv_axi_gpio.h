/****************************************************************************
 * arch/risc-v/src/mbv/hardware/mbv_axi_gpio.h
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Licensed to the Apache Software Foundation (ASF) under one or more
 * contributor license agreements.  See the NOTICE file distributed with
 * this work for additional information regarding copyright ownership.  The
 * ASF licenses this file to you under the Apache License, Version 2.0 (the
 * "License"); you may not use this file except in compliance with the
 * License.  You may obtain a copy of the License at
 *
 *   http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS, WITHOUT
 * WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.  See the
 * License for the specific language governing permissions and limitations
 * under the License.
 *
 ****************************************************************************/

#ifndef __ARCH_RISCV_SRC_MBV_HARDWARE_MBV_AXI_GPIO_H
#define __ARCH_RISCV_SRC_MBV_HARDWARE_MBV_AXI_GPIO_H

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

/* AXI GPIO register offsets (AMD PG144).  The channel 2 registers exist if
 * the core was generated with C_IS_DUAL, the interrupt registers if it was
 * generated with C_INTERRUPT_PRESENT.
 */

#define AXI_GPIO_DATA_OFFSET    0x000 /* Channel 1 data */
#define AXI_GPIO_TRI_OFFSET     0x004 /* Channel 1 direction, 1 = input */
#define AXI_GPIO2_DATA_OFFSET   0x008 /* Channel 2 data */
#define AXI_GPIO2_TRI_OFFSET    0x00c /* Channel 2 direction, 1 = input */
#define AXI_GPIO_GIER_OFFSET    0x11c /* Global interrupt enable */
#define AXI_GPIO_ISR_OFFSET     0x120 /* IP interrupt status, toggle on
                                       * write */
#define AXI_GPIO_IER_OFFSET     0x128 /* IP interrupt enable */

/* Global Interrupt Enable Register (GIER) */

#define AXI_GPIO_GIER_GIE       (1u << 31)

/* IP ISR / IP IER: an input of the channel changed */

#define AXI_GPIO_INT_CH1        (1 << 0)
#define AXI_GPIO_INT_CH2        (1 << 1)

#endif /* __ARCH_RISCV_SRC_MBV_HARDWARE_MBV_AXI_GPIO_H */
