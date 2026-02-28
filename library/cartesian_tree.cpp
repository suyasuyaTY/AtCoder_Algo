// https://drken1215.hatenablog.com/entry/2023/10/19/025800
#include <stack>
#include <vector>

using namespace std;

template <class T> struct CartesianTree {
  int root;  // root
  vector<int> par, left, right;

  CartesianTree() : root(0) {}
  CartesianTree(const vector<T>& v) : root(0), par(v.size(), -1), left(v.size(), -1), right(v.size(), -1) {
    stack<int> st;
    st.push(0);

    for (int k = 1; k < ssize(v); k++) {
      if (v[st.top()] > v[k]) {
        int child = -1;
        while (!st.empty() && v[st.top()] > v[k]) {
          child = st.top();
          st.pop();
        }

        par[child] = k;

        if (st.empty()) {
          right[k] = child;
        } else {
          right[st.top()] = k;

          par[k] = st.top();
          left[k] = child;
        }
      } else {
        right[st.top()] = k;
        par[k] = st.top();
      }
      st.push(k);
    }
  }
};