# Ray Tracing demo

## Description

This project is a C++ application that performs various operations involving 3D graphics, including ray tracing and rendering. It uses several libraries such as OpenCV for image processing and JsonCpp for JSON parsing.

## Features

- Ray tracing and rendering
- JSON configuration parsing
- Image processing with OpenCV

## Dependencies

- C++11 or later
- OpenCV
- JsonCpp

### Prerequisites

Ensure you have the following dependencies installed:

- **OpenCV**: Follow the [OpenCV installation guide](https://www.tutorialspoint.com/how-to-save-an-image-in-opencv-using-cplusplus).
- **JsonCpp**: Install JsonCpp using `sudo apt install libopencv-dev` (For systems such as Ubuntu)
               Follow the guide [JsonCPP installation guide for Mac users](https://www.geeksforgeeks.org/how-to-install-opencv-for-c-on-macos/)

### Using the program

1. Clone the repository:
   ```sh
   git clone https://collaborating.tuhh.de/e-10/teaching/oop/exo/2024/g4/uppercut-ursula.git
   cd uppercut-ursula/project

2. Compile the program:
    make clean
    make

3. Modify input.json

4. run the program:
    ./output.exe

5. For more information:
    ./documentation

### Documentation generation
1. Installation of Doxygen

    **Ubuntu-like systems**:
    sudo apt update
    sudo apt install doxygen

    **macOS**:
    brew install doxygen

    **Fedora**:
    sudo dnf install Doxygen

    **Arch Linus**:
    sudo pacman -S doxygen

    **CentOS-like systems**:
    sudo yum install doxygen

2. Verifying installation:

    doxygen --version

3. Generate a Configuration file:

    doxygen -g

4. Edit the Configuration file:

    Open the Doxyfile in a text editor and modify the settings as needed. Key settings to configure include:

    **PROJECT_NAME**: Set the name of your project.

    **OUTPUT_DIRECTORY**: Specify the directory where the documentation will be generated.

    **INPUT**: List the directories and files to be scanned for documentation.

    **FILE_PATTERNS**: Specify the file patterns to include (e.g., *.cpp, *.hpp, *h).

    **RECURSIVE**: Enable recursive scanning of directories if needed.

5. Run Doxygen:

    (Optional **update Doxyfile**: doxygen -u Doxyfile)

    doxygen Doxyfile

6. View the Documentation

    Open the generated HTML documentation by navigating to the html directory inside the output directory and opening the index.html file in a web browser.