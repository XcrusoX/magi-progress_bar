#include <fstream>
#include <iostream>
#include <string>

bool copyFileWithProgress(const std::string& srcPath, const std::string& destPath) {
    std::ifstream src(srcPath, std::ios::binary | std::ios::ate);
    if (!src.is_open()) {
        std::cerr << "[MAGI-01] Cannot open source file: " << srcPath << "\n";
        return false;
    }

    std::streamoff totalSize = src.tellg();
    if (totalSize < 0) {
        std::cerr << "[MAGI-01] Failed to determine source file size.\n";
        return false;
    }
    src.seekg(0, std::ios::beg);

    std::ofstream dest(destPath, std::ios::binary | std::ios::trunc);
    if (!dest.is_open()) {
        std::cerr << "[MAGI-01] Cannot open destination file: " << destPath << "\n";
        return false;
    }

    char buffer[8192];
    std::streamoff bytesCopied = 0;
    const int barWidth = 40;

    while (src.read(buffer, sizeof(buffer)) || src.gcount() > 0) {
        std::streamsize bytesRead = src.gcount();
        dest.write(buffer, bytesRead);
        if (!dest) {
            std::cerr << "\n[MAGI-01] Write error on destination file.\n";
            return false;
        }
        bytesCopied += bytesRead;

        float progress = (totalSize > 0)
            ? static_cast<float>(bytesCopied) / static_cast<float>(totalSize)
            : 1.0f;
        int pos = static_cast<int>(barWidth * progress);

        std::cout << "\r[";
        for (int i = 0; i < barWidth; i++) {
            if (i < pos) std::cout << "=";
            else if (i == pos) std::cout << ">";
            else std::cout << " ";
        }
        std::cout << "] " << static_cast<int>(progress * 100.0f) << "% " << std::flush;
    }

    if (totalSize == 0) {
        std::cout << "[========================================] 100%";
    }
    std::cout << "\nTRANSFER COMPLETE: " << bytesCopied << " bytes written.\n";
    return true;
}

int main(int argc, char* argv[]) {
    if (argc < 3) {
        std::cerr << "USAGE: " << argv[0] << " <source> <destination>\n";
        return 1;
    }
    return copyFileWithProgress(argv[1], argv[2]) ? 0 : 1;
}
