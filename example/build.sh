#!/bin/bash

# QLogger Example Build Script

echo "Building QLogger Example..."

# Create build directory if it doesn't exist
if [ ! -d "build" ]; then
    echo "Creating build directory..."
    mkdir build
fi

# Navigate to build directory
cd build

# Configure with CMake
echo "Configuring with CMake..."
cmake ..

# Check if configuration was successful
if [ $? -eq 0 ]; then
    echo "Configuration successful. Building..."
    
    # Build the project
    cmake --build .
    
    # Check if build was successful
    if [ $? -eq 0 ]; then
        echo "Build successful!"
        echo ""
        echo "To run the example:"
        echo "  ./QLoggerExample"
        echo ""
        echo "Or from the build directory:"
        echo "  cd build && ./QLoggerExample"
    else
        echo "Build failed!"
        exit 1
    fi
else
    echo "CMake configuration failed!"
    exit 1
fi

