#include <iostream>
#include <string>
#include <cryptopp/sha.h>
#include <cryptopp/hex.h>
#include <cryptopp/files.h>
#include <cryptopp/filters.h>

using namespace CryptoPP;

int main(int argc, char* argv[])
{
    if (argc != 2) {
        std::cout << "Использование: " << argv[0] << " <файл>" << std::endl;
        return 1;
    }
    try {
        SHA256 hash;
        std::string digest;
        FileSource(argv[1], true,
            new HashFilter(hash,
                new HexEncoder(new StringSink(digest), false)));
        std::cout << digest << std::endl;
    } catch (const Exception& e) {
        std::cerr << "Ошибка: " << e.what() << std::endl;
        return 1;
    }
    return 0;
}
