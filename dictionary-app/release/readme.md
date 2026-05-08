# Setting up the environment in CLion using Cmake

In Settings/Build, Execution, Deployment/Toolchains:   
You can choose the compiler 
arguments/options can be given in the CMakeLists.txt

## Linux CLion:
`/usr/bin/g++-10` would be the default path for the g++ compiler.

## Windows CLion
Same path as the one in linux but you have to choose WSL and set is as default then give it the `/usr/bin/g++-10`

## Setting up Valgrind for WSL2
Under Settings/ Build, Execution, Deployment/ Dynamic Analysis Tools/ Valgrind

## Things not showing up in console
Click on the profile i.e. `Debug` or `Release` click `Edit cmake profiles` and click

## Passing Command Line Arguments And Console Outputs not being generated
Click the App icon next to the hammer, click profiles then type in program arguments.  
Checkmark the Emulate Terminal in the output console.
