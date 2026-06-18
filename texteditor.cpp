#include <iostream>
#include <fstream>
#include <vector>
#include <string>

#ifdef _WIN32
    #include <conio.h>
#else
    #include <termios.h>
    #include <unistd.h>
#endif

#define CTRL_KEY(k) ((k) & 0x1f)

char readKey() {
#ifdef _WIN32
    return _getch();
#else
    char buf = 0;
    struct termios old = {0};
    if (tcgetattr(0, &old) < 0) perror("tcsetattr()");
    old.c_lflag &= ~ICANON;
    old.c_lflag &= ~ECHO;
    old.c_cc[VMIN] = 1;
    old.c_cc[VTIME] = 0;
    if (tcsetattr(0, TCSANOW, &old) < 0) perror("tcsetattr ICANON");
    if (read(0, &buf, 1) < 0) perror("read()");
    old.c_lflag |= ICANON;
    old.c_lflag |= ECHO;
    if (tcsetattr(0, TCSAD_NOW, &old) < 0) perror("tcsetattr ~ICANON");
    return buf;
#endif
}

void refreshScreen(const std::string& buffer, const std::string& filename, const std::string& statusMessage) {
#ifdef _WIN32
    std::system("cls");
#else
    std::system("clear");
#endif

    std::cout << "=========================================================\n";
    std::cout << " Minimalist Text Editor | File: " << (filename.empty() ? "[New File]" : filename) << "\n";
    std::cout << " Shortcuts: Ctrl+S = Save | Ctrl+O = Open | Ctrl+Q = Quit \n";
    std::cout << "=========================================================\n\n";

    std::cout << buffer;
    
    if (!statusMessage.empty()) {
        std::cout << "\n\n---------------------------------------------------------\n";
        std::cout << "Status: " << statusMessage << "\n";
    }
}

void saveFile(const std::string& buffer, std::string& filename, std::string& status) {
    if (filename.empty()) {
        std::cout << "\n\nEnter file name to save as: ";
        std::getline(std::cin, filename);
    }
    
    std::ofstream outFile(filename);
    if (outFile.is_open()) {
        outFile << buffer;
        status = "File saved successfully to '" + filename + "'";
    } else {
        status = "Error: Could not save file.";
    }
}

void openFile(std::string& buffer, std::string& filename, std::string& status) {
    std::cout << "\n\nEnter file name to open: ";
    std::getline(std::cin, filename);

    std::ifstream inFile(filename);
    if (inFile.is_open()) {
        std::string line;
        buffer = "";
        while (std::getline(inFile, line)) {
            buffer += line + "\n";
        }
        status = "Opened '" + filename + "' successfully.";
    } else {
        status = "Error: File '" + filename + "' not found.";
        filename = "";
    }
}

int main() {
    std::string textBuffer = "";
    std::string currentFilename = "";
    std::string statusBar = "Ready. Start typing...";

    while (true) {
        refreshScreen(textBuffer, currentFilename, statusBar);
        char c = readKey();

        if (c == CTRL_KEY('q')) {
            std::cout << "\nExiting Editor. Goodbye!\n";
            break;
        }
        else if (c == CTRL_KEY('s')) {
            saveFile(textBuffer, currentFilename, statusBar);
        }
        else if (c == CTRL_KEY('o')) {
            openFile(textBuffer, currentFilename, statusBar);
        }
        else if (c == 8 || c == 127) {
            if (!textBuffer.empty()) {
                textBuffer.pop_back();
                statusBar = "Editing...";
            }
        }
        else if (c == 10 || c == 13) {
            textBuffer += "\n";
            statusBar = "Editing...";
        }
        else if (c >= 32 && c <= 126) {
            textBuffer += c;
            statusBar = "Editing...";
        }
    }

    return 0;
}