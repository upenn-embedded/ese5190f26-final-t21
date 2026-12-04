#define F_CPU 16000000UL

#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/atomic.h>
#include <util/delay.h>
#include <stdint.h>

#include "car.h"

/*-------------------- Pin Settings --------------------*/

#define LEFT        PD0
#define FORWARD     PD1
#define BACKWARD    PD2
#define RIGHT       PD3

#define PI_LEFT_INPUT    PD4
#define PI_RIGHT_INPUT   PC1
#define PI_FORWARD_INPUT PC2
#define MODE_BUTTON      PB7

#define RED_LED     PD6
#define BLUE_LED    PD5

#define TRIG        PB2
#define ECHO        PB0

/*-------------------- Car Settings --------------------*/

#define FORWARD_SPEED       0.2f
#define REVERSE_SPEED      -0.3f
#define BRAKE_VALUE        -1.0f
#define ANGLE               0.6f

#define BRAKE_TIME          200UL
#define NEUTRAL_TIME        100UL
#define CONTROL_PERIOD      10UL

/*-------------------- Sensor Settings --------------------*/

#define PRESSURE_THRESHOLD  500
#define DISTANCE_THRESHOLD  40.0f

#define ULTRASONIC_PERIOD   60UL
#define ECHO_TIMEOUT        30UL
#define MODE_BUTTON_DEBOUNCE 50UL

/*-------------------- System Timer --------------------*/

static volatile uint32_t millis = 0;

ISR(TIMER0_COMPA_vect)
{
    millis++;
}

void Timer_Init(void)
{
    TCCR0A = 0;
    TCCR0B = 0;
    TCNT0 = 0;

    OCR0A = 249;

    TIFR0 = (1 << OCF0A);
    TIMSK0 = (1 << OCIE0A);

    // CTC mode
    TCCR0A = (1 << WGM01);

    // Prescaler = 64
    TCCR0B = (1 << CS01) | (1 << CS00);

    sei();
}

uint32_t Get_Time(void)
{
    uint32_t time;

    ATOMIC_BLOCK(ATOMIC_RESTORESTATE)
    {
        time = millis;
    }

    return time;
}

/*-------------------- ADC --------------------*/

void ADC_Init(void)
{
    DDRC &= ~(1 << PC0);
    PORTC &= ~(1 << PC0);

    ADMUX = (1 << REFS0);

    ADCSRA = (1 << ADEN)
           | (1 << ADPS2)
           | (1 << ADPS1)
           | (1 << ADPS0);

    DIDR0 |= (1 << ADC0D);
}

uint16_t ADC_Read(void)
{
    ADCSRA |= (1 << ADSC);

    while (ADCSRA & (1 << ADSC));

    return ADC;
}

/*-------------------- Ultrasonic Sensor --------------------*/

static volatile uint16_t echo_start = 0;
static volatile uint16_t echo_ticks = 0;

static volatile uint8_t echo_rising = 0;
static volatile uint8_t echo_ready = 0;
static volatile uint8_t echo_waiting = 0;

static uint32_t last_trigger_time = 0;

static float distance_cm = 0.0f;
static uint8_t distance_valid = 0;

static uint8_t Mode_Button_Update(uint32_t now)
{
    static uint8_t last_button_state = 0;
    static uint8_t stable_button_state = 0;
    static uint32_t last_button_change_time = 0;

    uint8_t button_state =
        (PINB & (1 << MODE_BUTTON)) == 0u;

    if (button_state != last_button_state)
    {
        last_button_state = button_state;
        last_button_change_time = now;
    }

    if (now - last_button_change_time >= MODE_BUTTON_DEBOUNCE &&
        stable_button_state != last_button_state)
    {
        stable_button_state = last_button_state;
        return stable_button_state;
    }

    return 0u;
}

/* Echo pin change interrupt */

ISR(PCINT0_vect)
{
    if (!echo_waiting)
        return;

    if (PINB & (1 << ECHO))
    {
        echo_start = TCNT1;
        echo_rising = 1;
    }
    else if (echo_rising)
    {
        echo_ticks = (uint16_t)(TCNT1 - echo_start);

        echo_rising = 0;
        echo_ready = 1;
        echo_waiting = 0;
    }
}

void Ultrasonic_Init(void)
{
    // Trigger: PB2 output
    DDRB |= (1 << TRIG);
    PORTB &= ~(1 << TRIG);

    // Echo: PB0 input
    DDRB &= ~(1 << ECHO);
    PORTB &= ~(1 << ECHO);

    // Timer1: Normal mode
    TCCR1A = 0;
    TCCR1B = 0;
    TCNT1 = 0;

    // Prescaler = 8
    TCCR1B = (1 << CS11);

    // Enable pin change interrupt for PB0
    PCMSK0 |= (1 << PCINT0);
    PCIFR = (1 << PCIF0);
    PCICR |= (1 << PCIE0);
}

void Ultrasonic_Trigger(void)
{
    ATOMIC_BLOCK(ATOMIC_RESTORESTATE)
    {
        echo_ready = 0;
        echo_rising = 0;
        echo_waiting = 1;
    }

    PORTB &= ~(1 << TRIG);
    _delay_us(2);

    PORTB |= (1 << TRIG);
    _delay_us(10);

    PORTB &= ~(1 << TRIG);
}

void Ultrasonic_Update(void)
{
    uint32_t now = Get_Time();

    uint16_t ticks = 0;
    uint8_t ready = 0;

    ATOMIC_BLOCK(ATOMIC_RESTORESTATE)
    {
        if (echo_ready)
        {
            ticks = echo_ticks;
            echo_ready = 0;
            ready = 1;
        }
    }

    if (ready)
    {
        /*
         * Timer3 tick = 0.5 us
         * Distance = ticks * 0.008575 cm
         */

        distance_cm = ticks * 0.008575f;

        if (distance_cm >= 2.0f &&
            distance_cm <= 400.0f)
        {
            distance_valid = 1;
        }
        else
        {
            distance_valid = 0;
        }
    }

    // Echo timeout
    if (now - last_trigger_time >= ECHO_TIMEOUT)
    {
        ATOMIC_BLOCK(ATOMIC_RESTORESTATE)
        {
            if (echo_waiting)
            {
                echo_waiting = 0;
                echo_rising = 0;
                distance_valid = 0;
            }
        }
    }

    // Trigger a new measurement every 60 ms
    if (now - last_trigger_time >= ULTRASONIC_PERIOD)
    {
        last_trigger_time = now;

        Ultrasonic_Trigger();
    }
}

/*-------------------- Sensor Alarm --------------------*/

void Sensor_Update(void)
{
    uint16_t pressure = ADC_Read();

    uint8_t pressure_alarm =
        (pressure >= PRESSURE_THRESHOLD);

    uint8_t distance_alarm =
        distance_valid &&
        (distance_cm <= DISTANCE_THRESHOLD);

    if (distance_alarm)
    {
        PORTD |= (1 << RED_LED);
    }
    else
    {
        PORTD &= ~(1 << RED_LED);
    }

    if (pressure_alarm)
    {
        PORTD |= (1 << BLUE_LED);
    }
    else
    {
        PORTD &= ~(1 << BLUE_LED);
    }
}

/*-------------------- State Machine --------------------*/

typedef enum
{
    IDLE,
    MOVING_FORWARD,
    BRAKING,
    WAIT_NEUTRAL,
    MOVING_BACKWARD

} CarState;

static CarState state = IDLE;

static uint32_t state_start_time = 0;

static uint8_t reverse_enabled = 0;

static float last_throttle = 0.0f;
static float last_steering = 0.0f;

/*-------------------- Error Handling --------------------*/

void Emergency_Stop(void)
{
    Car_stop();

    PORTD |= (1 << RED_LED);
    PORTD &= ~(1 << BLUE_LED);

    while (1);
}

/*-------------------- Output Control --------------------*/

void Throttle_Output(float value)
{
    if (value != last_throttle)
    {
        if (Car_setThrottle(value) != I2C_OK)
        {
            Emergency_Stop();
        }

        last_throttle = value;
    }
}

void Steering_Output(float value)
{
    if (value != last_steering)
    {
        if (Car_setSteering(value) != I2C_OK)
        {
            Emergency_Stop();
        }

        last_steering = value;
    }
}

/*-------------------- Steering Control --------------------*/

void Steering_Update(
    uint8_t portd_input,
    uint8_t portc_input,
    uint8_t auto_mode)
{
    uint8_t left;
    uint8_t right;

    if (auto_mode)
    {
        left = (portd_input & (1 << PI_LEFT_INPUT)) != 0u;
        right = (portc_input & (1 << PI_RIGHT_INPUT)) != 0u;
    }
    else
    {
        left = (portd_input & (1 << LEFT)) != 0u;
        right = (portd_input & (1 << RIGHT)) != 0u;
    }

    if (left && !right)
    {
        Steering_Output(-ANGLE);
    }
    else if (right && !left)
    {
        Steering_Output(ANGLE);
    }
    else
    {
        Steering_Output(0.0f);
    }
}

/*-------------------- Throttle Control --------------------*/

void Throttle_Update(
    uint8_t portd_input,
    uint8_t portc_input,
    uint8_t auto_mode)
{
    uint8_t forward = auto_mode
        ? ((portc_input & (1 << PI_FORWARD_INPUT)) != 0u)
        : ((portd_input & (1 << FORWARD)) != 0u);
    uint8_t backward = auto_mode
        ? 0u
        : ((portd_input & (1 << BACKWARD)) != 0u);

    uint32_t now = Get_Time();

    if (forward && backward)
    {
        forward = 0;
        backward = 0;
    }
    
    if (distance_valid &&
        distance_cm <= DISTANCE_THRESHOLD)
    {
        forward = 0;
    }

    switch (state)
    {
        case IDLE:

            if (forward)
            {
                Throttle_Output(FORWARD_SPEED);

                reverse_enabled = 0;
                state = MOVING_FORWARD;
            }
            else if (backward && reverse_enabled)
            {
                Throttle_Output(REVERSE_SPEED);

                state = MOVING_BACKWARD;
            }
            else
            {
                Throttle_Output(0.0f);
            }

            break;

        case MOVING_FORWARD:

            if (!forward)
            {
                Throttle_Output(BRAKE_VALUE);

                state_start_time = Get_Time();
                state = BRAKING;
            }

            break;

        case BRAKING:

            if (now - state_start_time >= BRAKE_TIME)
            {
                Throttle_Output(0.0f);

                state_start_time = Get_Time();
                state = WAIT_NEUTRAL;
            }

            break;

        case WAIT_NEUTRAL:

            if (now - state_start_time >= NEUTRAL_TIME)
            {
                reverse_enabled = 1;

                if (forward)
                {
                    Throttle_Output(FORWARD_SPEED);

                    reverse_enabled = 0;
                    state = MOVING_FORWARD;
                }
                else if (backward)
                {
                    Throttle_Output(REVERSE_SPEED);

                    state = MOVING_BACKWARD;
                }
                else
                {
                    state = IDLE;
                }
            }

            break;

        case MOVING_BACKWARD:

            if (!backward)
            {
                Throttle_Output(0.0f);

                state_start_time = Get_Time();
                state = WAIT_NEUTRAL;
            }

            break;

        default:

            Emergency_Stop();

            break;
    }
}

/*-------------------- Initialization --------------------*/

void Initialize(void)
{
    // ESP32 command inputs

    DDRD &= ~((1 << LEFT)
            | (1 << FORWARD)
            | (1 << BACKWARD)
            | (1 << RIGHT));

    PORTD &= ~((1 << LEFT)
             | (1 << FORWARD)
             | (1 << BACKWARD)
             | (1 << RIGHT));

    // Raspberry Pi inputs are active-high; leave their pull-ups disabled.
    DDRD &= ~(1 << PI_LEFT_INPUT);
    PORTD &= ~(1 << PI_LEFT_INPUT);

    DDRC &= ~(1 << PI_RIGHT_INPUT);
    PORTC &= ~(1 << PI_RIGHT_INPUT);

    DDRC &= ~(1 << PI_FORWARD_INPUT);
    PORTC &= ~(1 << PI_FORWARD_INPUT);

    // Xplained Mini onboard button is active-low on PB7.
    DDRB &= ~(1 << MODE_BUTTON);
    PORTB |= (1 << MODE_BUTTON);

    // Indicator LEDs

    DDRD |= (1 << RED_LED)
          | (1 << BLUE_LED);

    PORTD &= ~((1 << RED_LED)
             | (1 << BLUE_LED));

    ADC_Init();

    Ultrasonic_Init();
}

/*-------------------- Main --------------------*/

int main(void)
{
    Initialize();

    if (Car_init() != I2C_OK)
    {
        Emergency_Stop();
    }

    Timer_Init();

    uint32_t last_control_time = Get_Time();
    uint8_t auto_mode = 0u;

    while (1)
    {
        Ultrasonic_Update();

        uint32_t now = Get_Time();

        if (now - last_control_time >= CONTROL_PERIOD)
        {
            last_control_time = now;

            if (Mode_Button_Update(now))
            {
                auto_mode = !auto_mode;
            }

            uint8_t portd_input = PIND;
            uint8_t portc_input = PINC;

            Throttle_Update(portd_input, portc_input, auto_mode);

            Steering_Update(portd_input, portc_input, auto_mode);

            Sensor_Update();
        }
    }
}