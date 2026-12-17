/*
 * Whack-a-Mole pad: the Funduino joystick shield on an Arduino Uno, connected to the
 * Raspberry Pi over USB. Reads the buttons and the joystick and sends every change over the
 * serial port, 115200 baud, one line per event:
 *
 *   B <button> <1 = pressed | 0 = released> <t_us>      e.g.  B A 1 18234120
 *   J <x 0-1023> <y 0-1023> <t_us>                         e.g.  J 512 730 18250003
 *
 * t_us is micros() of the Arduino at the moment the change was seen. It is the Arduino's own
 * clock, not the Raspberry Pi's, and it wraps around after about 71 minutes.
 *
 * Every button edge is sent as it is, including contact bounce. Filtering is up to the Pi.
 */

const uint8_t PINS[] = { 2, 3, 4, 5, 6, 7, 8 };          /* shield: A B C D E F, K = joystick press */
const char    NAMES[] = { 'A', 'B', 'C', 'D', 'E', 'F', 'K' };
const uint8_t COUNT = sizeof PINS;

uint8_t       last[sizeof PINS];
unsigned long last_joy_ms;
int           last_x = -100, last_y = -100;

void setup()
{
    Serial.begin(115200);
    for (uint8_t i = 0; i < COUNT; i++) {
        pinMode(PINS[i], INPUT_PULLUP);
        last[i] = digitalRead(PINS[i]);
    }
    Serial.println("HELLO whack-pad 1");
}

void loop()
{
    for (uint8_t i = 0; i < COUNT; i++) {
        const uint8_t v = digitalRead(PINS[i]);
        if (v != last[i]) {
            const unsigned long t = micros();
            last[i] = v;
            Serial.print("B ");
            Serial.print(NAMES[i]);
            Serial.print(v == LOW ? " 1 " : " 0 ");      /* the buttons pull to GND when pressed */
            Serial.println(t);
        }
    }

    if (millis() - last_joy_ms >= 20) {                   /* joystick 50 times per second, on change */
        last_joy_ms = millis();
        const int x = analogRead(A0), y = analogRead(A1);
        if (abs(x - last_x) > 4 || abs(y - last_y) > 4) {
            last_x = x;
            last_y = y;
            Serial.print("J ");
            Serial.print(x);
            Serial.print(' ');
            Serial.print(y);
            Serial.print(' ');
            Serial.println(micros());
        }
    }
}
