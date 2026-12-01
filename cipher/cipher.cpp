#include <iostream>
#include <fstream>
#include <string>
#include <unistd.h>
#include <cryptopp/aes.h>
#include <cryptopp/modes.h>
#include <cryptopp/pwdbased.h>
#include <cryptopp/sha.h>
#include <cryptopp/osrng.h>
#include <cryptopp/files.h>
#include <cryptopp/filters.h>
#include <cryptopp/secblock.h>

using namespace CryptoPP;

static void usage(const char* name)
{
    std::cout << "Использование: " << name
              << " -m <enc|dec> -i <входной файл> -o <выходной файл> -p <пароль>\n"
              << "  -m  режим: enc - зашифрование, dec - расшифрование\n"
              << "  -i  файл с исходными данными\n"
              << "  -o  файл для записи результата\n"
              << "  -p  пароль для формирования ключа\n";
}

// ключ AES-128 вырабатывается из пароля и соли функцией PBKDF2
static void make_key(const std::string& pwd, const SecByteBlock& salt, SecByteBlock& key)
{
    PKCS5_PBKDF2_HMAC<SHA256> pbkdf;
    pbkdf.DeriveKey(key, key.size(), 0,
                    (const CryptoPP::byte*)pwd.data(), pwd.size(),
                    salt, salt.size(), 10000);
}

int main(int argc, char* argv[])
{
    std::string mode, inf, outf, pwd;
    int c;
    while ((c = getopt(argc, argv, "m:i:o:p:")) != -1) {
        switch (c) {
        case 'm': mode = optarg; break;
        case 'i': inf = optarg; break;
        case 'o': outf = optarg; break;
        case 'p': pwd = optarg; break;
        default: usage(argv[0]); return 1;
        }
    }
    if ((mode != "enc" && mode != "dec") || inf.empty() || outf.empty() || pwd.empty()) {
        usage(argv[0]);
        return 1;
    }

    try {
        SecByteBlock salt(16), iv(AES::BLOCKSIZE), key(AES::DEFAULT_KEYLENGTH);

        if (mode == "enc") {
            AutoSeededRandomPool rng;
            rng.GenerateBlock(salt, salt.size());
            rng.GenerateBlock(iv, iv.size());
            make_key(pwd, salt, key);

            std::ofstream out(outf, std::ios::binary);
            if (!out) { std::cerr << "Не удалось открыть " << outf << std::endl; return 1; }
            // в начало выходного файла пишем соль и вектор инициализации
            out.write((const char*)salt.data(), salt.size());
            out.write((const char*)iv.data(), iv.size());

            CBC_Mode<AES>::Encryption enc(key, key.size(), iv);
            FileSource(inf.c_str(), true,
                new StreamTransformationFilter(enc, new FileSink(out)));
        } else {
            std::ifstream in(inf, std::ios::binary);
            if (!in) { std::cerr << "Не удалось открыть " << inf << std::endl; return 1; }
            in.read((char*)salt.data(), salt.size());
            in.read((char*)iv.data(), iv.size());
            if (!in) { std::cerr << "Файл слишком короткий" << std::endl; return 1; }
            make_key(pwd, salt, key);

            CBC_Mode<AES>::Decryption dec(key, key.size(), iv);
            FileSource(in, true,
                new StreamTransformationFilter(dec, new FileSink(outf.c_str())));
        }
    } catch (const Exception& e) {
        std::cerr << "Ошибка: " << e.what() << std::endl;
        return 1;
    }
    return 0;
}
