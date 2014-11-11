# This is a separate shell script to compile the BMS tests using gcc.
# We use MPLAB X for compiling to the microprocessor itself, but it
# doesn't handle compiling to run natively. This allows us to test
# externally on the computer itself.

# Compile test version of timer
gcc -c timer.c -o timer.o

# Compile timer test
gcc -DUNIT_TESTING timer.o Timer_Test.c -lm -o Timer_Test

# Compile BMS into linkable object.
# Define TESTING flag to avoid linking microchip specific code
gcc -DUNIT_TESTING -c ../Sources/BMS.c -o BMS.o

# Compile BMS tests and link BMS object to them
gcc -DUNIT_TESTING BMS.o timer.o BMS_Test.c -o BMS_Test
