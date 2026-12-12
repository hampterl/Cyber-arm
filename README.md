# Cyber-arm
Inspired by Projectile Launch System from Cyberpunk 2077  

This is a ESP32 project that includes servo motors, a flex sensor, a laser and much 3D Modeling.  
I went through much trial and error with the design of the Cyberarm/Projectile launch system and a great learning experience. 

### Some errors I ran into include:  
- 3D model tolerances
- design errors
- springs to weak
- springs to hard
- many spring fails
- weak spots (3d models)
- whole redesign from shoot-system

In summery I had the most problems with Cad and design of the whole thing and with springs.

Also the redesign was important since I first used a Solenoid for the locking mechanism of the actual shooting-system but I it got stuck and locked in place from the springs so I could not retrackt it (pull the trigger)
because of it being to weak, only a 5V 1A solenoid and the power supply came from the ESP32 so it was even weaker than 1A. So I switched to a servo that would act as the trigger.

I am sufficiently satisfied how it turned out since I was just having fun building it, that it was a fun learning experience and not a project that had to be "perfect".

### Possible improvements include:
- A circuit board (I was to lazy to make one and just soldered every connection to the chip, I know this is not a good option)
- better 3d design
- stronger servos

To see images how it turned out and how it looks see the dir "Images" where I posted photos, CAD files are in the dir "Cad" and the code in "Internal".  

### Project is not finished yet

## Author
Hampterl 
