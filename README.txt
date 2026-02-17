[Mastermind Game](doku/Mastermind.png)

Mastermind Game

This is a classic Mastermind game implemented using Qt and C++. Test your deduction skills against the computer to crack the secret color code!

1.  Table of Contents
    *   Mastermind Game
        *   Table of Contents
        *   1. Game Explanation and Rules
        *   2. Project Overview
        *   3. Technology Used
        *   4. Key Source Files
        *   5. How to Build and Run
            *   Prerequisites
            *   Building on Linux (Ubuntu/Debian-based)
        *   6. How to Deploy
            *   6.1. AppImage with linuxdeployqt
            *   6.2. Windows with windeployqt
        *   7. How to Execute
            *   7.1. Linux
            *   7.2. Windows
        *   8. License
        *   9. Score Table File Location

1.  Game Explanation and Rules

    Mastermind is a code-breaking game where one player (the computer in this case) sets a secret code, and the other player (you!) tries to guess it.

    The Goal: Guess the secret combination of 4 colors in the fewest possible moves.

    Gameplay:
    1.  The computer chooses a secret code of 4 colored pegs. Colors can be repeated.
    2.  You make a guess by selecting 4 colors for the current row and clicking the "OK" button.
    3.  After each guess, you receive feedback in the form of small pegs:
        *   Black Peg: A color is correct and in the correct position.
        *   White Peg: A color is correct but in the wrong position.
        *   No peg: A color is not in the secret code at all, or it has already been accounted for by a black or white peg.
    4.  Use the feedback to refine your subsequent guesses.
    5.  You have a limited number of guesses (default 8, configurable).
    6.  The game ends when you guess the correct code (4 black pegs) or run out of guesses.

2.  Project Overview

    This project is a graphical implementation of the classic Mastermind game. It features a custom-themed user interface built with Qt widgets, dynamic game board generation based on difficulty settings (entropy), and a score-tracking system that saves top 20 scores per difficulty level to a CSV file. The game is designed to be cross-platform, with a focus on Linux deployment via AppImage.

3.  Technology Used

    *   GUI Framework: Qt 6 (C++)
    *   Language: C++17
    *   Build System: CMake
    *   Vibe coding using Gemini models

4.  Key Source Files

    *   main.cpp: Entry point of the application. Initializes the QApplication and MainWindow.
    *   mainwindow.h, mainwindow.cpp, mainwindow.ui: Define the main game window, its logic, UI elements, and game mechanics (board drawing, guess evaluation, game flow).
    *   configurationdialog.h, configurationdialog.cpp, configurationdialog.ui: Dialog for configuring game settings like the number of available colors (entropy) and player name.
    *   scoretabledialog.h, scoretabledialog.cpp, scoretabledialog.ui: Dialog for displaying the top 20 scores, loaded from mastermind_results.csv. Allows viewing past game records.
    *   scoreentry.h: A simple struct to define the data structure for a single score entry, used for reading from and writing to the CSV.
    *   path_helper.h: Utility header providing a helper function to determine the correct path for the mastermind_results.csv file, especially when deployed as an AppImage.
    *   resources/Adaptic.qss: Stylesheet for custom application theming.
    *   CMakeLists.txt: CMake build configuration file.

5.  How to Build and Run from source

    Prerequisites

    *   Qt 6 Development Libraries: Install the necessary Qt 6 development packages.
        *   For Debian/Ubuntu:
            
            sudo apt update
            sudo apt install build-essential cmake qt6-base-dev
            
    *   CMake: Already included in build-essential.

    Building on Linux (Ubuntu/Debian-based)

    1.  Clone the repository:
        
        git clone https://github.com/yourusername/Mastermind.git
        cd Mastermind
        
    2.  Create a build directory and configure CMake:
        
        mkdir build
        cd build
        cmake ..
        
    3.  Compile the application:
        
        cmake --build .
        
    After successful compilation, the executable will be located in the build directory.

6.  How to Deploy

    6.1. AppImage with linuxdeployqt

        linuxdeployqt is a tool that helps bundle Qt applications into self-contained AppImages, making them easy to distribute across different Linux distributions.

        1.  Download linuxdeployqt:
            
            wget https://github.com/probonopd/linuxdeployqt/releases/download/continuous/linuxdeployqt-continuous-x86_64.AppImage
            chmod a+x linuxdeployqt-continuous-x86_64.AppImage
            
        2.  Run linuxdeployqt on your executable:
            Navigate to your build directory (where your Mastermind executable is located) and run:
            
            ./linuxdeployqt-continuous-x86_64.AppImage Mastermind -appimage
            
            This command will analyze your Mastermind executable, collect all its dependencies (Qt libraries, plugins, etc.), and bundle them into a single Mastermind-<arch>.AppImage file in your build directory.

            Note: You might need to specify the Qt plugins directory if linuxdeployqt fails to find them automatically. E.g., linuxdeployqt Mastermind -appimage -qmldir=/path/to/Qt/6.x.x/gcc_64/qml. For simple widget applications, it usually works out of the box.

    6.2. Windows with windeployqt

        For deploying the Mastermind game on Windows, windeployqt is an essential tool provided by Qt. It collects all necessary Qt libraries, plugins, and dependencies into your application's directory, allowing it to run on systems without a Qt installation.

        Recommendation: Use MinGW 64-bit Kit

        For building and deploying Qt applications on Windows, it is highly recommended to use the **MinGW 64-bit kit** (GCC-based toolchain) provided by the Qt installer, rather than MSVC (Microsoft Visual C++).

        Advantages of MinGW over MSVC for Qt Deployment:
        *   Simpler Deployment: Applications built with MinGW often result in smaller deployment packages and simpler dependency management because MinGW links dynamically to libgcc, libstdc++, etc., which are usually self-contained within the MinGW environment or easily bundled. MSVC-built applications often require redistributable packages for the C++ runtime, adding another layer of complexity.
        *   Fewer External Dependencies: MinGW-built applications generally have fewer external runtime dependencies compared to MSVC-built ones, making deployment more straightforward.
        *   GCC Compatibility: If you are coming from a Linux development environment, MinGW provides a GCC-compatible toolchain, which can make cross-platform development feel more consistent.

        Deployment Steps (with MinGW)

        1.  Build the application: Ensure your application is built in Release mode using a MinGW 64-bit kit in Qt Creator or from the command line with CMake.
            
            # Example for command line build (assuming build directory is 'build-mingw')
            cd build-mingw
            cmake -DCMAKE_BUILD_TYPE=Release ..
            cmake --build . --config Release
            
            Your Mastermind.exe will be located in the build output directory (e.g., build-mingw/Release/Mastermind.exe or build-mingw/Mastermind.exe).

        2.  Run windeployqt:
            Open the **Qt x.x.x 64-bit for Desktop (MinGW)** command prompt (available in your Start Menu under the Qt installation). Navigate to your application's executable directory and run windeployqt on your .exe file.
            
            # Example: If your .exe is in build-mingw/Release/
            cd path/to/your/project/build-mingw/Release/
            windeployqt Mastermind.exe
            
            This command will copy all necessary Qt DLLs, plugins, and other files next to your Mastermind.exe.

        3.  Optional: Clean Up:
            After windeployqt finishes, you might find some unnecessary files (like debug libraries, .pdb files, etc.) in the deployment folder. You can manually remove these to reduce the package size if desired.

        4.  Distribute:
            The entire folder containing Mastermind.exe and the files copied by windeployqt can now be zipped and distributed to other Windows machines.

7.  How to Run

    7.1. Linux
        *   From Build Directory:
            
            ./build/Mastermind
            
        *   Using the AppImage created with linuxdeployqt:
            
            ./Mastermind-x86_64.AppImage
            
            (Replace Mastermind-x86_64.AppImage with the actual filename generated by linuxdeployqt).

    7.2. Windows
        Run Mastermind.exe from directory where you run windeployqt

8.  License

    This project is licensed under the GNU General Public License v3.0 - see the LICENSE file for details.

9.  Score Table File Location

    The game saves its mastermind_results.csv file in the same directory as the executable.

    *   If running from the build directory: The file will be created in build/.
    *   If running as an AppImage: The file will be created in the directory where the Mastermind-x86_64.AppImage file is located. This ensures that your scores persist with your AppImage.
