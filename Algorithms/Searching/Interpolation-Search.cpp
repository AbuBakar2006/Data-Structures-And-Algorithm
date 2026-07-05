#include <iostream>
using namespace std;

int InterpolationSearch(int arr[], int size, int target)
{
    int low = 0;
    int high = size - 1;

    while (low <= high && target >= arr[low] && target <= arr[high])
    {
        if (arr[high] == arr[low])
        {
            if (arr[low] == target)
                return low;
            return -1;
        }

        int pos = low + ((double)(high - low) / (arr[high] - arr[low]) * (target - arr[low]));

        if (arr[pos] == target)
            return pos;
        if (arr[pos] < target)
            low = pos + 1;
        else
            high = pos - 1;
    }
    return -1;
}

int main()
{
    int arr[] = {2, 4, 9, 11, 13, 32, 43, 64};
    int n = sizeof(arr) / sizeof(arr[0]);
    int target = 32;

    int result = InterpolationSearch(arr, n, target);

    if (result != -1)
    {
        cout << "Element found at index: " << result << endl;
    }
    else
    {
        cout << "Element not found in the array." << endl;
    }
    return 0;
}