/*
 * This file is part of Cleanflight.
 *
 * Cleanflight is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * Cleanflight is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with Cleanflight.  If not, see <http://www.gnu.org/licenses/>.
 */

#include <stdint.h>

#include "platform.h"

#include "drivers/pwm_mapping.h"

/*
 * Plane-first defaults (applied on a fresh flash / "defaults"):
 *   S5 (LED pad PA15, TIM2) = motor / ESC
 *   S1-S4 (motor pads M1-M4, TIM8 + TIM3) = servos
 * A motor and a servo can't share a timer, and this board has only five
 * outputs, so this is the only layout that gives 1 motor + 4 servos.
 * Set the timers back to AUTO in the Outputs tab to use the board on a quad.
 */
void targetConfiguration(void)
{
    timerOverridesMutable(timer2id(TIM2))->outputMode = OUTPUT_MODE_MOTORS;
    timerOverridesMutable(timer2id(TIM8))->outputMode = OUTPUT_MODE_SERVOS;
    timerOverridesMutable(timer2id(TIM3))->outputMode = OUTPUT_MODE_SERVOS;
}
