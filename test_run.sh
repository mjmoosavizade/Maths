#!/bin/bash
cd /home/mj/Maths/build

# Test basic derivative examples
echo "Testing Basic Derivative Examples..."
echo "1" | timeout 10s ./math_examples

echo -e "\n\nTesting Product Rule Examples..."
echo "2" | timeout 10s ./math_examples

echo -e "\n\nTesting Interactive Expression Builder..."
echo "3" | timeout 10s ./math_examples
