// H1: Hash functions used in Lab 10 and the past papers
#include <iostream>
#include <string>
using namespace std;

// 1. Division method for int keys, safe for negative keys
int intHash(int key, int M) {
    return ((key % M) + M) % M;
}

// 2. ASCII-sum hash for strings (Spring'20 style)
int asciiSumHash(string s, int M) {
    int sum = 0;
    for (int i = 0; i < (int)s.length(); i++)
        sum += s[i];
    return sum % M;
}

// 3. Polynomial string hash (Lab 10 manual: base 256, mod at every step)
int polyHash(string s, int M) {
    int h = 0;
    for (int i = 0; i < (int)s.length(); i++)
        h = (h * 256 + s[i]) % M;
    return h;
}

// 4. Two uppercase letters ("AB") -> 0..675, then into M slots (books / flight codes)
int twoLetterHash(string code, int M) {
    int value = (code[0] - 'A') * 26 + (code[1] - 'A');
    return value % M;
}

// 5. Second hash for double hashing: never returns 0
int hash2(int key, int R) {          // R is a prime smaller than the table size
    return R - (((key % R) + R) % R);
}

int main() {
    cout << "intHash(50, 7)   = " << intHash(50, 7) << endl;
    cout << "intHash(-3, 7)   = " << intHash(-3, 7) << "   (plain -3 % 7 gives " << (-3 % 7) << ")" << endl;
    cout << "asciiSum(cat,11) = " << asciiSumHash("cat", 11) << endl;
    cout << "asciiSum(act,11) = " << asciiSumHash("act", 11) << "   (anagrams always collide)" << endl;
    cout << "polyHash(cat,11) = " << polyHash("cat", 11) << endl;
    cout << "polyHash(act,11) = " << polyHash("act", 11) << endl;
    cout << "twoLetter(AB,20) = " << twoLetterHash("AB", 20) << endl;
    cout << "twoLetter(AV,20) = " << twoLetterHash("AV", 20) << "   (21 % 20 = 1, collides with AB)" << endl;
    cout << "hash2(85, 7)     = " << hash2(85, 7) << endl;
    cout << "hash2(-85, 7)    = " << hash2(-85, 7) << endl;
    return 0;
}
