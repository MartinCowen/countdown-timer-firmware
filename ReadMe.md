# Countdown Timer for Children's Games

STM32C031C6 based firmware for https://github.com/MartinCowen/countdown-timer-hardware PCB

Very simple to use timer, just press a button and it counts down to zero.  
Change to a different period or cancel at any time.  
Shows time left in minutes and seconds, and progress in 10% steps to completion.  
Goes into low current standby on completion to be able to run off USB battery bank.  
Options for mute, tune etc read from DIP switches when button pressed.  

Full write up on blog posts:  
 - [Hardware Design](https://blog.martincowen.me.uk/countdown-timer-for-childrens-games-hardware-design.html)  
 - [Firmware Design](https://blog.martincowen.me.uk/countdown-timer-for-childrens-games-firmware-design.html)  
 - [Finite State Machine Design](https://blog.martincowen.me.uk/using-finite-state-machines-to-implement-modal-applications.html)  
 - [Build on Windows with GCC, CMake, Ninja](https://blog.martincowen.me.uk/building-embedded-c-applications-on-windows-with-gcc-cmake-and-ninja.html)  
 - [Unit Testing using CppUTest](https://blog.martincowen.me.uk/unit-testing-embedded-c-off-target-with-cpputest-on-windows.html)  

Can be used as a sample project to get started with finite state machines with auto-generated code, debugging C projects with VS Code, or unit testing with CppUTest.

## Building  
Builds on 
 - STM32CubeIDE 1.19.0 using GNU11 C 13.3.1 compiler for target AND 
 - Windows using GCC C11 10.3.0 using VS Code, CMake, Ninja.

Debug Build, not optimised `-O0`  
RAM:    Used 1.93kB/12kB, 16%  
Flash:  Used 17.9kB/32kB, 56%  

Release Build, optimised for size `-Os`  
RAM:    Used 1.91kB/12kB, 16%  
Flash:  Used 10kB/32kB, 31%  

## Unit Tests  
[Using CppUTest](https://blog.martincowen.me.uk/unit-testing-embedded-c-off-target-with-cpputest-on-windows.html), see the [test folder](/tests/), for cpp files

## Programming Target
STLINK-V3MINIE with ribbon cable from [STM32C0316-DK](https://www.st.com/en/evaluation-tools/stm32c0316-dk.html)

