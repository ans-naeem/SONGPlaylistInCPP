#include <iostream>
#include "Playlist.h"



using namespace std;

int LengthOfMaximumSubArray(int arr[], int len, int k);

int main() {
    Playlist playlist;

    std::cout << "==== Music Playlist Manager ====\n";
    playlist.addSong();  // test functionality #1
    playlist.addSong();  // test functionality #1
    playlist.deleteSong();  // test functionality #2
    playlist.playNext(); // test functionality #3

    return 0;
}

int LengthOfMaximumSubArray(int arr[], int len, int k)
{
    int p1 = 0, p2 = 1, count = 0, sum = 0;
    bool useSum = false;
    bool checkForZero = false;

    while (p1 < len && p2 < len)
    {
        if (checkForZero)
        {
            if (p2 + 1 < len && arr[p2 + 1] == 0)
            {
                count++;
                p2++;
            }
            else
            {
                sum = 0;
                checkForZero = false;
                p1++;
                p2++;
            }
        }
        else
        {
            if (p1 + 1 == p2)
            {
                if (arr[p1] + arr[p2] == k)
                {
                    count = max(count, p2 - p1 + 1);
                    sum = k;
                    checkForZero = true;
                }
                else if (arr[p1] + arr[p2] > k)
                {
                    p2++;
                    p1++;
                }
                else
                {
                    sum = arr[p1] + arr[p2];
                    p2++;
                }
            }
            else
            {
                if (sum + arr[p2] == k)
                {
                    count = max(count, p2 - p1 + 1);
                    checkForZero = true;
                    sum = k;
                }
                else if (sum + arr[p2] > k)
                {
                    sum = sum+arr[p2]-arr[p1];
                    p1++;
                    p2++;
                }
                else
                {
                    sum = sum + arr[p2];
                    p2++;
                }
            }
        }
    }
    return count; // ✅ Now function returns something
}
