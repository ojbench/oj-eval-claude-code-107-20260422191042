#include <iostream>
#include <cstdio>
#include <algorithm>

using namespace std;

namespace LIST
{

    struct NODE {
        int data;
        NODE *next;
        NODE(int x) : data(x), next(nullptr) {}
    };

    NODE *head = nullptr;
    int len = 0;

    void init() {
        head = nullptr;
        len = 0;
    }

    // Returns the i-th node (0-indexed)
    NODE* move(int i) {
        if (len == 0) return nullptr;
        NODE *curr = head;
        for (int k = 0; k < i; ++k) {
            curr = curr->next;
        }
        return curr;
    }

    void insert(int i, int x) {
        NODE *new_node = new NODE(x);
        if (len == 0) {
            head = new_node;
            head->next = head;
        } else if (i == 0) {
            NODE *last = move(len - 1);
            new_node->next = head;
            last->next = new_node;
            head = new_node;
        } else {
            NODE *prev = move(i - 1);
            new_node->next = prev->next;
            prev->next = new_node;
        }
        len++;
    }

    void remove(int i) {
        if (len == 0) return;
        NODE *to_delete = nullptr;
        if (len == 1) {
            to_delete = head;
            head = nullptr;
        } else if (i == 0) {
            NODE *last = move(len - 1);
            to_delete = head;
            head = head->next;
            last->next = head;
        } else {
            NODE *prev = move(i - 1);
            to_delete = prev->next;
            prev->next = to_delete->next;
        }
        delete to_delete;
        len--;
    }

    void remove_insert(int i) {
        if (len <= 1 || i == len - 1) return;

        if (i == 0) {
            head = head->next;
        } else {
            NODE *prev = move(i - 1);
            NODE *node_to_move = prev->next;
            NODE *last = move(len - 1);

            prev->next = node_to_move->next;
            last->next = node_to_move;
            node_to_move->next = head;
        }
    }

    void get_length() {
        printf("%d\n", len);
    }

    void query(int i) {
        if (i >= len || i < 0) {
            printf("-1\n");
        } else {
            NODE *curr = move(i);
            printf("%d\n", curr->data);
        }
    }

    void get_max() {
        if (len == 0) {
            printf("-1\n");
            return;
        }
        int max_val = head->data;
        NODE *curr = head->next;
        for (int k = 1; k < len; ++k) {
            if (curr->data > max_val) max_val = curr->data;
            curr = curr->next;
        }
        printf("%d\n", max_val);
    }

    void clear() {
        if (len == 0) return;
        NODE *curr = head;
        for (int k = 0; k < len; ++k) {
            NODE *next_node = curr->next;
            delete curr;
            curr = next_node;
        }
        head = nullptr;
        len = 0;
    }

}

int main()
{
    int n;
    if (scanf("%d", &n) != 1) return 0;
    int op, x, p;
    LIST::init();
    for (int _ = 0; _ < n; ++_)
    {
        if (scanf("%d", &op) != 1) break;
        switch(op) {
            case 0:
                LIST::get_length();
                break;
            case 1:
                scanf("%d %d", &p, &x);
                LIST::insert(p, x);
                break;
            case 2:
                scanf("%d", &p);
                LIST::query(p);
                break;
            case 3:
                scanf("%d", &p);
                LIST::remove(p);
                break;
            case 4:
                scanf("%d", &p);
                LIST::remove_insert(p);
                break;
            case 5:
                LIST::get_max();
                break;
        }
    }
    LIST::clear();
    return 0;
}
