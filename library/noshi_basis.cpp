// xor の基底
#include <algorithm>
#include <vector>

using namespace std;

int main() {
  vector<unsigned long long> input, basis;
  for (auto A : input) {
    for (auto b : basis)
      if ((A ^ b) < A) A ^= b;
    for (auto &b : basis)
      if ((b ^ A) < b) b ^= A;
    if (A) basis.push_back(A);
  }

  ranges::sort(basis);
}