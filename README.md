# NOTES
Wake enable and Sleep Enable reset to 1, so at a default state that are enabled.

# Activity 1 LED (1k ohm) blinking with sleep_ms (500)
We are seeing a nominal 20 mA which is about 100 mW of power consumed 

# LED blinking with a thread
We are seeing a nominal 23 mA which is about 115 mW of power consumed 

# CPU 100% 
We are seeing a consistant 20 mA which is about 100 mW of power consumed 

# Interrupt
at a 1 kHz wave we see a nominal current of 14 mA, which is 70 mW of power consumed. Another frquency we tried was 50 kHz and there we see a nominal current draw of 34 mA which gives us 170 mW of power consumed/

# sleep_alarm
with the sleep demo we see when it is awake we are drawing around 17 mA, and when it is asleep we are drawing ~1.2 mA. this means when we are awake we are drawing 85 mW of power and when asleep we were drawing around 6 mW of power.

# dormant
with the dormant code we see that it will go into a sleep mode that draws ~0.88 mA of current, which is 4.4 mW of power. When we apply a rising edge we wake up and begin to draw 17mA of current which gives us 85 mW of power draw


