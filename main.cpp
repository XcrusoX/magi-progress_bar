#include <iostream>
#include <fstream>
#include <string>

void copyFileWithProgress(const std::string& srcPath, const std::string& destPath) {
    std::ifstream src(srcPath, std::ios::binary | std::ios::ate);
    if (!src.is_open()) {
        std::cerr << "EMERGENCY: Cannot open source file.\n";
        return;
    }

    std::streamsize totalSize = src.tellg();
    src.seekg(0, std::ios::beg);

    std::ofstream dest(destPath, std::ios::binary);
    if (!dest.is_open()) {
        std::cerr << "EMERGENCY: Cannot open destination file.\n";
        return;
    }

    char buffer[8192];
    std::streamsize bytesCopied = 0;
    const int barWidth = 40;

    while (src.read(buffer, sizeof(buffer)) || src.gcount() > 0) {
        std::streamsize byteRead = src.gcount();
        dest.write(buffer, byteRead);
        bytesCopied += byteRead;

        float progress = static_cast<float>(bytesCopied) / totalSize;
        int pos = static_cast<int>(barWidth * progress);

        std::cout << "\r[";
        for (int i = 0; i < barWidth; i++) {
            if (i < pos) std::cout << "=";
            else if (i == pos) std::cout << ">";
            else std::cout << " ";
        }
        std::cout << "] " << static_cast<int>(progress * 100.0) << "% " << std::flush;
    }

    std::cout << "\nTRANSFER COMPLETE: " << bytesCopied << " bytes written.\n";
}

int main(int argc, char* argv[]) {
    if (argc < 3) {
        std::cout << "USAGE: ./magi-progress_bar <source> <destination>\n";
        return 1;
    }
    copyFileWithProgress(argv[1], argv[2]);
    return 0;
}
