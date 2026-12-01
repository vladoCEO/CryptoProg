# CryptoProg
cd hash
make
./hash test.txt
sha256sum test.txt
cd ../cipher
make
./cipher -m enc -i test.txt -o test.enc -p 12345
./cipher -m dec -i test.enc -o test.dec -p 12345
diff test.txt test.dec
sha256sum test.txt test.dec
