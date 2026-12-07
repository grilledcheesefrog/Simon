This is our two input Simon says game, the Arduino will output a sequence of blinking lights then you the player presses the buttons in the same sequence.
The game adds more inputs to each subsequent sequence each time you win a round.

# Tinkercad Sim
https://www.tinkercad.com/things/09RTaKdh2HJ-fantabulous-curcan-bruticus?sharecode=GKQFjALNSe1bd5PRH9_QLvlSMbHzMSpT6qP59EWEdAI 


# Some Unique Features 
-Customizable max level by changing the const on line 12
-Buzzer beeps whenever an input is detected or an output is given 
-We have a countdown sequence for starting the game so you are not surprised by the game starting.

# Materials Used 
- 1 Arduino Uno 
- 1 Breadboard 
- 2 Pushbuttons 
- 1 Green LED
- 1 Red LED
- 2 330 OHM Resistors
- 2 1k OHN Resistors 
- 1 Piezo Electric Buzzer 
- 13 Jumpe-Wires
- 3 Cans of diet orange crush (optional but highly recommended) 

# Pin-connections 
- Left LED -13
- Right LED 12
- Piezo 8 
- Left Button 5 
- Right Button 2

# How to Play 

Upload the code to the circuit and listen to the countdown, 
when a sequence of lights and tones go off try to remember it, after the sequence has played its your Job to repeat that sequence to the best of your ability. 
If you find the game to easy try messing with the constants at the start of the file, line 12 can add more levels and the constants just bellow that can be used to shorten the led pulse rate.
Getting the sequence correct lets you move on to the next level, but be careful! any wrong move will send you right back to the beginning 

  # Functions 
- configureHardware()	Configures the LEDs, buttons, and buzzer.

- runCountdown()	Plays the three-second countdown.

- pulseIndicator()	Activates one LED and its corresponding buzzer tone.

- pulseBothIndicators()	Activates both LEDs and the buzzer.

- readPlayerInput()	Reads and identifies player button presses.

- printSequenceLine()	Displays the generated sequence in the Serial Monitor.

- playSequence()	Displays the current sequence using LEDs and sounds.

- evaluatePlayerRound()	Checks whether the player's input matches the sequence.

- handleGameOver()	Displays the game-over feedback.

- playSimonSaysSession()	Controls the overall game progression.


 # Possible Improvements 

-Adding 4 LED's to make it a proper Simon says game. 

-Getting it to play a little song instead of just tones 

This project was done by graham and Aiden 

