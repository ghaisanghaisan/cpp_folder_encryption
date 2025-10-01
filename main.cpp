#include <fstream>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

bool XOR_ENCRYPT_DECRYPT(bool do_encrypt, const string &filename,
                         const string &key) {

  ifstream inp_file(filename, ios::binary);
  if (!inp_file) {
    cerr << "Error! Cannot read file." << endl;
    return false;
  }

  string outfilename;
  if (do_encrypt)
    outfilename = "enc_" + filename;
  else
    outfilename = "dec_" + filename;

  ofstream out_file(outfilename, ios::binary | ios::trunc);
  if (!out_file) {
    cerr << "Error! Cannot write to file." << endl;
    return false;
  }

  vector<char> buffer(4096);
  size_t key_len = key.length();
  size_t key_idx = 0;

  while (inp_file) {
    inp_file.read(buffer.data(), buffer.size());
    streamsize read_bytes = inp_file.gcount();

    for (streamsize i = 0; i < read_bytes; i++) {
      buffer[i] ^= key[key_idx % key_len];
      key_idx++;
    }

    out_file.write(buffer.data(), read_bytes);
  }

  return true;
}

int main(int argc, char *argv[]) {

  string mode = argv[1], filename = argv[2], key = argv[3];

  bool do_encrypt;
  if (mode == "enc")
    do_encrypt = true;
  else if (mode == "dec")
    do_encrypt = false;
  else {
    cout << "Incorrect usage";
  }

  if (XOR_ENCRYPT_DECRYPT(do_encrypt, filename, key)) {
    if (do_encrypt)
      cout << "File encrypted successfully" << endl;
    else
      cout << "File decrypted successfully" << endl;
  } else {
    cout << "ERROR Happened" << endl;
    return -1;
  }
  return 0;
}
