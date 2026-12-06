this is our two input Simon says game, the Arduino will output a sequence of blinking lights then you the player presses the buttons un the same sequence.
the game adds more inputs to each subsequent sequence each time you win a round.

some unique features 
customizable max level by changing the const on line 12
buzzer beeps whenever an input is detected or an output is given 
we have a countdown sequence for starting the game so you are not surprised by the game starting.

materials used 
1 Arduino ino 
1 breadboard 
2 pushbuttons 
1 green led 
1 red led 
2 330 ohm resistors
2 1k ohm resistors 
1 piezo electric buzzer 
13 jumper wires
3 cans of diet orange crush (optional but highly recommended) 

pin connections 
left led -13
right led 12
piezo 8 
left button 5 
right button 2

how to play 

upload the code to the circuit and listen to the countdown, 
when a sequence of lights and tones go off try to remember it, after the sequence has played its your Job to repeat that sequence to the best of your ability. 
if you find the game to easy try messing with the constants at the start of the file, line 12 can add more levels and the constants just bellow that canoe used to shorten the led pulse rate.
getting the sequence correct lets you move on to the next level, but be careful! any wrong move will send you right back to the beginning 

  functions 
configureHardware()	Configures the LEDs, buttons, and buzzer.

runCountdown()	Plays the three-second countdown.

pulseIndicator()	Activates one LED and its corresponding buzzer tone.

pulseBothIndicators()	Activates both LEDs and the buzzer.

readPlayerInput()	Reads and identifies player button presses.

printSequenceLine()	Displays the generated sequence in the Serial Monitor.

playSequence()	Displays the current sequence using LEDs and sounds.

evaluatePlayerRound()	Checks whether the player's input matches the sequence.

handleGameOver()	Displays the game-over feedback.

playSimonSaysSession()	Controls the overall game progression.


possible improvements 

adding 4 Leds to make it a proper Simon says game 
getting it to play a little song intead of just tones 

this project was done by graham and Aiden 

