#include "DES.h"
#include "permutation.h"
#include <iostream>
#include <string>
#include <vector>
using namespace std;

string round(string right_block, string key) {
    // Expand 32-bit right side to 48 bits
    string expanded = expansion(right_block);

    // Mix round key
    string xored = XOR(expanded, key, 48);

    // Substitute with S-boxes (back to 32 bits)
    string substituted = sBox(xored);

    // Shuffle bits with P-box
    return pBox(substituted);
}

// Clarisa's implementation of DES encryption

string encryption(string plaintext, vector<string> keys) {
    // Initial permutation
    string ip_block = "";
    for (int i = 0; i < 64; i++) {
        ip_block += plaintext[IP[i] - 1]; 
    }

    // Split into left and right 32 bit halves
    string left = ip_block.substr(0, 32);
    string right = ip_block.substr(32, 32);

    // Feistel rounds
    for (int i = 0; i < 16; i++) {
        string old_right = right;
        string f_output = round(right, keys[i]);

        // New right = old left XOR f(old right, key_i)
        right = XOR(left, f_output, 32);

        // New left = old right
        left = old_right;
    }

    // Swap after final round
    string pre_output = right + left;

    // Final permutation 
    string cipher = "";
    for (int i = 0; i < 64; i++) {
        cipher += pre_output[FP[i] - 1];
    }

    return cipher;
}

// Isabelle's implementation of DES decryption

string decryption(string encrypted, vector<string> keys) {

    // initial permutation on the ciphertext
    string ip = "";

    for (int i = 0; i < 64; i++) {
        ip += encrypted[IP[i] - 1]; 
    }

    // split into left and right 32 bit halves
    string left = ip.substr(0, 32);
    string right = ip.substr(32, 32);

    // feistel rounds (keys in reverse order)
    for (int i = 15; i >= 0; i--) {
        string old_right = right;
        string f_output = round(right, keys[i]);

        // new right = old left XOR f(old right, key_i)
        right = XOR(left, f_output, 32);

        // new left = old right
        left = old_right;
    }

    // swap after final round
    string pre_output = right + left;

    // final permutation
    string plaintext = "";
    for (int i = 0; i < 64; i++) {
        plaintext += pre_output[FP[i] - 1];
    }

    return plaintext;
}