#include <iostream>

using namespace std;

void Swap(int& a, int& b)
{
    int temp = a;
    a = b;
    b = temp;
}

void Heapify(int arr[], int size, int rootIndex)
{
    int largest = rootIndex;
    int left = 2 * rootIndex + 1;
    int right = 2 * rootIndex + 2;

    if (left < size && arr[left] > arr[largest])
    {
        largest = left;
    }

    if (right < size && arr[right] > arr[largest])
    {
        largest = right;
    }

    if (largest != rootIndex)
    {
        Swap(arr[rootIndex], arr[largest]);
        Heapify(arr, size, largest);
    }
}

void HeapSort(int arr[], int size)
{
    for (int i = size / 2 - 1; i >= 0; i--)
    {
        Heapify(arr, size, i);
    }

    for (int i = size - 1; i > 0; i--)
    {
        Swap(arr[0], arr[i]);
        Heapify(arr, i, 0);
    }
}

void DisplayArr(int arr[], int size)
{
    for (int i = 0; i < size; i++)
    {
        cout << arr[i] << " ";
    }
    cout << endl;
}

int main()
{
    int arr[] = {4, 9, 13, 43, 2, 32, 11, 64};
    int n = sizeof(arr) / sizeof(arr[0]);
    cout << "Before Sorting" << endl;
    DisplayArr(arr, n);
    HeapSort(arr, n);
    cout << "After Sorting" << endl;
    DisplayArr(arr, n);
    return 0;
}
