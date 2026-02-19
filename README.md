![Mastermind Game](Mastermind.png)  

# Mastermind Game  

This is a classic Mastermind game implemented using Qt and C++. Test your deduction skills against the computer to crack the secret color code!  

## Game Explanation and Rules  

Mastermind is a code-breaking game where one player (the computer in this case) sets a secret code, and the other player (you!) tries to guess it.  

The Goal: Guess the secret combination of 4 colors in the fewest possible moves.  

### Gameplay:  
1.  The computer chooses a secret code of 4 colored pegs. Colors can be repeated.  
2.  You make a guess by selecting 4 colors for the current row and clicking the "OK" button.  
3.  After each guess, you receive feedback in the form of small pegs:  
    *   Black Peg: A color is correct and in the correct position.  
    *   White Peg: A color is correct but in the wrong position.  
    *   No peg: A color is not in the secret code at all, or it has already been accounted for by a black or white peg.  
4.  Use the feedback to refine your subsequent guesses.  
5.  You have a limited number of guesses (default 8, configurable).  
6.  The game ends when you guess the correct code (4 black pegs) or run out of guesses.  

## Project Overview  

This project is a graphical implementation of the classic Mastermind game. It features a custom-themed user interface built with Qt widgets, dynamic game board generation based on difficulty settings (entropy), and a score-tracking system that saves top 20 scores per difficulty level to a CSV file. The game is designed to be cross-platform, with a focus on Linux deployment via AppImage.  

## Technology Used  

*   GUI Framework: C++ Qt 6 (v6.5.3.)
*   Language: C++17  
*   Build System: CMake  
*   Vibe coding using Gemini models  

## Key Source Files  

*   main.cpp: Entry point of the application. Initializes the QApplication and MainWindow.  
*   mainwindow.h, mainwindow.cpp, mainwindow.ui: Define the main game window, its logic, UI elements, and game mechanics (board drawing, guess evaluation, game flow).  
*   configurationdialog.h, configurationdialog.cpp, configurationdialog.ui: Dialog for configuring game settings like the number of available colors (entropy) and player name.  
*   scoretabledialog.h, scoretabledialog.cpp, scoretabledialog.ui: Dialog for displaying the top 20 scores, loaded from mastermind_results.csv. Allows viewing past game records.  
*   scoreentry.h: A simple struct to define the data structure for a single score entry, used for reading from and writing to the CSV.  
*   path_helper.h: Utility header providing a helper function to determine the correct path for the mastermind_results.csv file, especially when deployed as an AppImage.  
*   resources/Adaptic.qss: Stylesheet for custom application theming.  
*   CMakeLists.txt: CMake build configuration file.  

## How to Build and Run from source  

### Prerequisites

*   Qt 6 Development Libraries: Install the necessary Qt 6 development packages.  
    *   By using official installer (recommended):  
        - Go to open source installer version, at [opensource qt installer](https://www.qt.io/development/download-qt-installer-oss), pick your OS, download installer,
        - run and follow install instructions  
        linux:  
         chmod u+x  qt-online-installer-linux-x64-4.10.0.run  
         ./qt-online-installer-linux-x64-4.10.0.run  
        
     
    *   Manualy, example for Debian/Ubuntu:  
        >sudo apt update  
        sudo apt install build-essential cmake qt6-base-dev  qt6-tools-dev  

### Building on Linux (Ubuntu/Debian-based)

1.  Clone the repository:  
    >git clone  [https://gitlab.com/zvone.cu/Mastermind.git](https://gitlab.com/zvone.cu/Mastermind.git)  
    cd Mastermind  
    
2.  Create a build directory and configure CMake:  
    >mkdir build  
    cd build  
    cmake ..     
    *(add path to Qt if you manually installed QT:  -DCMAKE_PREFIX_PATH=~/Qt/6.x.x/gcc_64 or /opt/Qt/6.x.x/gcc_64 if you installed it globally with root )*
    
3.  Compile the application:  
    >cmake --build .  
    
>After successful compilation, the executable will be located in the build directory.  
  You can also use Qt_creator IDE to automatize this tasks, if you installed it with official installer in previous step

## How to Deploy  

### AppImage with linuxdeployqt

linuxdeployqt is a tool that helps bundle Qt applications into self-contained AppImages, making them easy to distribute across different Linux distributions.  

1.  Download linuxdeployqt:  
    
    >wget [https://github.com/probonopd/linuxdeployqt/releases/download/continuous/linuxdeployqt-continuous-x86_64.AppImage](https://github.com/probonopd/linuxdeployqt/releases/download/continuous/linuxdeployqt-continuous-x86_64.AppImage)  
    chmod a+x linuxdeployqt-continuous-x86_64.AppImage  
    
2.  Run linuxdeployqt on your executable:  
    Navigate to your build directory (where your Mastermind executable is located) and run:  
    
    >./linuxdeployqt-continuous-x86_64.AppImage Mastermind -appimage  
    
    This command will analyze your Mastermind executable, collect all its dependencies (Qt libraries, plugins, etc.), and bundle them into a single Mastermind-<arch>.AppImage file in your build directory.  

    Note: You might need to specify the Qt plugins directory if linuxdeployqt fails to find them automatically. E.g., linuxdeployqt Mastermind -appimage -qmldir=/path/to/Qt/6.x.x/gcc_64/qml. For simple widget applications, it usually works out of the box.  
    For detailed instructions you can read in [linuxdeployqt](https://github.com/probonopd/linuxdeployqt)

### Windows with windeployqt

For deploying the Mastermind game on Windows, windeployqt is an essential tool provided by Qt. It collects all necessary Qt libraries, plugins, and dependencies into your application's directory, allowing it to run on systems without a Qt installation.  

Recommendation: Use MinGW 64-bit Kit  
For building and deploying Qt applications on Windows, it is highly recommended to use the **MinGW 64-bit kit** (GCC-based toolchain) provided by the Qt installer, rather than MSVC (Microsoft Visual C++).   

Advantages of MinGW over MSVC for Qt Deployment:    
*   Simpler Deployment: Applications built with MinGW often result in smaller deployment packages and simpler dependency management because MinGW links dynamically to libgcc, libstdc++, etc., which are usually self-contained within the MinGW environment or easily bundled. MSVC-built applications often require redistributable packages for the C++ runtime, adding another layer of complexity.  
*   Fewer External Dependencies: MinGW-built applications generally have fewer external runtime dependencies compared to MSVC-built ones, making deployment more straightforward.  
*   GCC Compatibility: If you are coming from a Linux development environment, MinGW provides a GCC-compatible toolchain, which can make cross-platform development feel more consistent.  

#### Deployment Steps (with MinGW)

1.  Build the application: Ensure your application is built in Release mode using a MinGW 64-bit kit in Qt Creator or from the command line with CMake.  
    
    Example for command line build (assuming build directory is 'build')  
    >cd build
    cmake ..  
    cmake --build .   
    
    Your Mastermind.exe will be located in the build output directory (e.g., build-mingw/Release/Mastermind.exe or build-mingw/Mastermind.exe).  

2.  Run windeployqt:  
    Open the **Qt x.x.x 64-bit for Desktop (MinGW)** command prompt (available in your Start Menu under the Qt installation). Navigate to your application's executable directory and run windeployqt on your .exe file.  
    
    Example: If your .exe is in build-mingw/Release/  
    >cd path/to/your/project/build-mingw/Release/  
    windeployqt Mastermind.exe  
    
    This command will copy all necessary Qt DLLs, plugins, and other files next to your Mastermind.exe.  

3.  Optional: Clean Up:  
    After windeployqt finishes, you might find some unnecessary files (like debug libraries, .pdb files, etc.) in the deployment folder. You can manually remove these to reduce the package size if desired.  

4.  Distribute:  
    The entire folder containing Mastermind.exe and the files copied by windeployqt can now be zipped and distributed to other Windows machines.  

## How to Run

### Linux
*   From Build Directory:  
    >./build/Mastermind  
    
*   Using the AppImage if created with linuxdeployqt:  
    >../Mastermind-x86_64.AppImage  
    
    (Replace Mastermind-x86_64.AppImage with the actual filename generated by linuxdeployqt).  

### Windows
Run Mastermind.exe from directory where you run windeployqt  

## License

This project is licensed under the GNU General Public License v3.0 - see the LICENSE file for details.  

## Score Table File Location

The game saves its mastermind_results.csv file in the same directory as the executable.  

*   If running from the build directory: The file will be created in build/.  
*   If running as an AppImage: The file will be created in the directory where the Mastermind-x86_64.AppImage file is located. This ensures that your scores persist with your AppImage.
