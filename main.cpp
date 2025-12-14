#include <iostream>
#include <cstdlib>
#include <ctime>
#include <pthread.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <unistd.h>

using namespace std;

const int N = 4;

struct Message {
    long mtype;
    int data[N];
    bool is_last;
};

int msgid;

void permute_unique(int arr[], int l, int r) {
    if (l == r) {
        Message msg;
        msg.mtype = 2;
        msg.is_last = false;
        for (int i = 0; i < N; i++)
            msg.data[i] = arr[i];

        msgsnd(msgid, &msg, sizeof(msg) - sizeof(long), 0);
        return;
    }

    bool used[10] = {false};

    for (int i = l; i <= r; i++) {
        if (used[arr[i]])
            continue;

        used[arr[i]] = true;

        swap(arr[l], arr[i]);
        permute_unique(arr, l + 1, r);
        swap(arr[l], arr[i]);
    }
}

void* worker(void*) {
    Message msg;
    msgrcv(msgid, &msg, sizeof(msg) - sizeof(long), 1, 0);

    permute_unique(msg.data, 0, N - 1);

    Message end;
    end.mtype = 2;
    end.is_last = true;
    msgsnd(msgid, &end, sizeof(end) - sizeof(long), 0);

    return nullptr;
}

int main() {
    srand(time(nullptr));

    msgid = msgget(IPC_PRIVATE, 0600 | IPC_CREAT);
    if (msgid < 0) {
        perror("msgget");
        return 1;
    }

    int nums[N];
    cout << "Generated numbers: ";
    for (int i = 0; i < N; i++) {
        nums[i] = rand() % 3;
        cout << nums[i] << " ";
    }
    cout << endl;

    Message msg;
    msg.mtype = 1;
    msg.is_last = false;
    for (int i = 0; i < N; i++)
        msg.data[i] = nums[i];

    msgsnd(msgid, &msg, sizeof(msg) - sizeof(long), 0);

    pthread_t thread;
    pthread_create(&thread, nullptr, worker, nullptr);

    int count = 0;
    while (true) {
        Message res;
        msgrcv(msgid, &res, sizeof(res) - sizeof(long), 2, 0);
        if (res.is_last)
            break;

        for (int i = 0; i < N; i++)
            cout << res.data[i] << " ";
        cout << endl;
        count++;
    }

    cout << "Total permutations: " << count << endl;

    pthread_join(thread, nullptr);
    msgctl(msgid, IPC_RMID, nullptr);

    return 0;
}
