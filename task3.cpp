#include <iostream>
using namespace std;

int missingPositiveInt(int nums[], int n);

int main() {
    cout << "Hello, world!" << endl;
        int arr[4] = {3,4,-1,1 };
        cout << "The first missing positive integer is: " << missingPositiveInt(arr, 4) << endl;

    return 0;
}

void swap(int &a, int &b) {
    int temp = a;
    a = b;
    b = temp;
}

int missingPositiveInt(int nums[], int n) {
    for (int i = 0; i < n; i++) {
        while (nums[i] >= 1 && nums[i] <= n && nums[nums[i] - 1] != nums[i]) 
        {
            swap(nums[i], nums[nums[i] - 1]);
        }
    }
    for (int i = 0; i < n; i++) {
        if (nums[i] != i + 1) {
            return i + 1;
        }
    }
    return n + 1;
}

