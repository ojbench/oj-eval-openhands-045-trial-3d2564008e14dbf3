#include <cstdio>
#include <iostream>

using namespace std;

const int MAXN = 500000 + 5;

struct Treap {
    int ch[MAXN][2], key[MAXN], prio[MAXN], cnt[MAXN], sz[MAXN];
    int root, tot;
    unsigned int seed;

    Treap() : root(0), tot(0), seed(123456789u) {
        sz[0] = 0;
    }

    unsigned int rnd() {
        seed ^= seed << 13;
        seed ^= seed >> 17;
        seed ^= seed << 5;
        return seed;
    }

    int new_node(int x) {
        ++tot;
        key[tot] = x;
        prio[tot] = (int)rnd();
        cnt[tot] = 1;
        sz[tot] = 1;
        ch[tot][0] = ch[tot][1] = 0;
        return tot;
    }

    void push_up(int u) {
        sz[u] = sz[ch[u][0]] + sz[ch[u][1]] + cnt[u];
    }

    void rotate(int &u, int d) {
        int v = ch[u][d ^ 1];
        ch[u][d ^ 1] = ch[v][d];
        ch[v][d] = u;
        push_up(u);
        push_up(v);
        u = v;
    }

    void insert(int &u, int x) {
        if (!u) {
            u = new_node(x);
            return;
        }
        if (key[u] == x) {
            ++cnt[u];
        } else {
            int d = x > key[u];
            insert(ch[u][d], x);
            if (prio[ch[u][d]] > prio[u]) rotate(u, d ^ 1);
        }
        push_up(u);
    }

    void erase(int &u, int x) {
        if (!u) return;
        if (key[u] == x) {
            if (cnt[u] > 1) {
                --cnt[u];
            } else if (!ch[u][0] || !ch[u][1]) {
                u = ch[u][0] ? ch[u][0] : ch[u][1];
                return;
            } else if (prio[ch[u][0]] > prio[ch[u][1]]) {
                rotate(u, 1);
                erase(ch[u][1], x);
            } else {
                rotate(u, 0);
                erase(ch[u][0], x);
            }
        } else {
            erase(ch[u][x > key[u]], x);
        }
        if (u) push_up(u);
    }

    int predecessor(int x) {
        int u = root;
        int ans = -1;
        while (u) {
            if (key[u] < x) {
                ans = key[u];
                u = ch[u][1];
            } else {
                u = ch[u][0];
            }
        }
        return ans;
    }

    int successor(int x) {
        int u = root;
        int ans = -1;
        while (u) {
            if (key[u] > x) {
                ans = key[u];
                u = ch[u][0];
            } else {
                u = ch[u][1];
            }
        }
        return ans;
    }

    bool empty() {
        return root == 0;
    }

    void insert(int x) {
        insert(root, x);
    }

    void erase(int x) {
        erase(root, x);
    }
};

Treap tr;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    int pos = 0;
    int dir = 1;
    char op[20];

    for (int i = 0; i < n; ++i) {
        scanf("%s", op);
        if (op[0] == 'a' && op[1] == 'd') {
            int x;
            scanf("%d", &x);
            tr.insert(x);
        } else if (op[0] == 'c') {
            int x;
            scanf("%d", &x);
            tr.erase(x);
        } else if (op[0] == 'l') {
            printf("%d\n", pos);
        } else {
            if (tr.empty()) continue;
            int up = tr.successor(pos);
            int down = tr.predecessor(pos);
            if (dir) {
                if (up != -1) {
                    pos = up;
                } else {
                    dir = 0;
                    pos = down;
                }
            } else {
                if (down != -1) {
                    pos = down;
                } else {
                    dir = 1;
                    pos = up;
                }
            }
            tr.erase(pos);
        }
    }
    return 0;
}
