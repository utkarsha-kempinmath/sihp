#include <iostream>
using namespace std;

class HeapSort
{
    int arr[100], n;

public:
    void getData()
    {
        cout << "Enter number of elements: ";
        cin >> n;

        cout << "Enter elements:\n";

        for (int i = 0; i < n; i++)
        {
            cin >> arr[i];
        }
    }

    void heapifyAsc(int n, int i)
    {
        int largest = i;
        int left = 2 * i + 1;
        int right = 2 * i + 2;

        if (left < n &&
            arr[left] > arr[largest])
        {
            largest = left;
        }

        if (right < n &&
            arr[right] > arr[largest])
        {
            largest = right;
        }

        if (largest != i)
        {
            swap(arr[i], arr[largest]);

            heapifyAsc(n, largest);
        }
    }

    void ascending()
    {
        for (int i = n / 2 - 1; i >= 0; i--)
        {
            heapifyAsc(n, i);
        }

        for (int i = n - 1; i > 0; i--)
        {
            swap(arr[0], arr[i]);

            heapifyAsc(i, 0);
        }

        cout << "\nAscending Order:\n";

        for (int i = 0; i < n; i++)
        {
            cout << arr[i] << " ";
        }
    }

    void heapifyDesc(int n, int i)
    {
        int smallest = i;
        int left = 2 * i + 1;
        int right = 2 * i + 2;

        if (left < n &&
            arr[left] < arr[smallest])
        {
            smallest = left;
        }

        if (right < n &&
            arr[right] < arr[smallest])
        {
            smallest = right;
        }

        if (smallest != i)
        {
            swap(arr[i], arr[smallest]);

            heapifyDesc(n, smallest);
        }
    }

    void descending()
    {
        for (int i = n / 2 - 1; i >= 0; i--)
        {
            heapifyDesc(n, i);
        }

        for (int i = n - 1; i > 0; i--)
        {
            swap(arr[0], arr[i]);

            heapifyDesc(i, 0);
        }

        cout << "\nDescending Order:\n";

        for (int i = 0; i < n; i++)
        {
            cout << arr[i] << " ";
        }
    }
};

int main()
{
    HeapSort h;

    h.getData();

    h.ascending();
    h.descending();

    return 0;
}