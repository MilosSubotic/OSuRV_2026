/*
 * Project: Apollo 11, alarm 1202 (overload handling)
 *
 * Starting point. It builds and runs as is: the attitude loop reads the MPU6050 at 100 Hz, the
 * display shows an artificial horizon, and button M switches the "rendezvous radar" on and off.
 * With the radar off everything is fine. Switch it on and watch imu_task miss its deadlines.
 *
 *   config.h      pins, timing, priorities
 *   mpu6050.c     the sensor                                  (ready)
 *   attitude.c    pitch and roll, complementary filter        (ready)
 *   oled.c        display driver and drawing                  (ready)
 *   display.c     artificial horizon                          (ready)
 *   outputs.c     trace pins, alarm LED, buzzer               (ready)
 *   i2c_bus.c     the shared I2C bus                          <- TODO
 *   radar.c       the spurious interrupts                     <- TODO
 *   stats.c       counters                                    <- TODO
 *   tasks.c       imu, executive, display, radar, telemetry   <- TODO
 *
 * Keep the board still for a second after reset: the gyro is being calibrated.
 */

#include "tasks.h"

void app_main(void)
{
    tasks_start();
}
