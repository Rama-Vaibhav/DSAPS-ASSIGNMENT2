#include <iostream>
using namespace std;
template<typename T>
class vector {
    T* arr;
    int capacity_limit;
    int curr_idx;

public:
    vector() {
        arr = new T[1];
        capacity_limit = 1;
        curr_idx = 0;
    }

    void push_back(T data) {
        if (curr_idx == capacity_limit) {
            T* old_arr = arr;
            arr = new T[2 * capacity_limit];
            for (int i = 0; i < capacity_limit; i++) {
                arr[i] = old_arr[i];
            }
            capacity_limit *= 2;
            delete[] old_arr;
        }
        arr[curr_idx++] = data;
    }

    void pop_back() {
        if (curr_idx > 0) {
            curr_idx--;
        }
    }

    T& operator[](int index) {
        return arr[index];
    }

    bool empty() const {
        return curr_idx == 0;
    }

    T& back() {
        return arr[curr_idx - 1];
    }

    T peek() const {
        if (curr_idx > 0) {
            return arr[curr_idx - 1];
        }
        return T{};
    }

    int size() const {
        return curr_idx;
    }

    // Removes element at given index
    void erase(int index) {
        if (index < 0 || index >= curr_idx) {
            return;
        }
        for (int i = index; i < curr_idx - 1; i++) {
            arr[i] = arr[i + 1];
        }
        curr_idx--;
    }

    
};

class MaxPriorityQueue {
    vector<int> heap;

    void heapify_up(int index) {
        if (index == 0)
            return;
        int parent = (index - 1) / 2;
        if (heap[index] > heap[parent]) {
            swap(heap[index], heap[parent]);
            heapify_up(parent);
        }
    }

    void heapify_down(int index) {
        int largest = index;
        int left = 2 * index + 1;
        int right = 2 * index + 2;
        int n = heap.size();

        if (left < n && heap[left] > heap[largest])
            largest = left;
        if (right < n && heap[right] > heap[largest])
            largest = right;

        if (largest != index) {
            swap(heap[index], heap[largest]);
            heapify_down(largest);
        }
    }

public:
    void push(int val) {
        heap.push_back(val);
        heapify_up(heap.size() - 1);
    }

    int top() {
        if (heap.empty())
            throw runtime_error("Heap is empty");
        return heap[0];
    }

    void pop() {
        if (heap.empty())
            throw runtime_error("Heap is empty");

        heap[0] = heap.back();
        heap.pop_back();
        heapify_down(0);
    }

    bool empty() {
        return heap.empty();
    }

    int size() {
        return heap.size();
    }
};

class MinPriorityQueue {
    vector<int> heap;

    void heapify_up(int index) {
        if (index == 0)
            return;
        int parent = (index - 1) / 2;
        if (heap[index] < heap[parent]) {
            swap(heap[index], heap[parent]);
            heapify_up(parent);
        }
    }

    void heapify_down(int index) {
        int smallest = index;
        int left = 2 * index + 1;
        int right = 2 * index + 2;
        int n = heap.size();

        if (left < n && heap[left] < heap[smallest])
            smallest = left;
        if (right < n && heap[right] < heap[smallest])
            smallest = right;

        if (smallest != index) {
            swap(heap[index], heap[smallest]);
            heapify_down(smallest);
        }
    }

public:
    void push(int val) {
        heap.push_back(val);
        heapify_up(heap.size() - 1);
    }

    int top() {
        if (heap.empty())
            throw runtime_error("Heap is empty");
        return heap[0];
    }

    void pop() {
        if (heap.empty())
            throw runtime_error("Heap is empty");

        heap[0] = heap.back();
        heap.pop_back();
        heapify_down(0);
    }

    bool empty() {
        return heap.empty();
    }

    int size() {
        return heap.size();
    }
};
class Multiset
{
	vector<int> data;
public:
    Multiset() {}
    void insert(int num)
    {
        if(data.empty()) {
            data.push_back(num);
            return;
        }
        int l = 0;
        int r = data.size()-1;
        while(l<=r)
        {
            int mid=(l+r)/2;
            if(data[mid]<num)
                l=mid+1;
            else
                r=mid-1;
        }
        data.push_back(0);  // Make space
        for(int i=data.size()-1;i>l;i--)
        {
            data[i]=data[i-1];
        }
        data[l]=num;
    }

    void erase(int num)
    {
        int l=0;
        int r=data.size()-1;
        while(l<=r)
        {
            int mid=(l+r)/ 2;
            if (data[mid]< num)
                l=mid+1;
            else if (data[mid]>num)
                r=mid-1;
            else
            {
                data.erase(mid);  // Call your own vector's erase(index)
                return;
            }
        }
    }

    int size()
    {
        return data.size();
    }

    double getMedian()
    {
        int n=data.size();
        if(n==0) return 0;
        if(n%2==1)
            return data[n / 2];
        else
            return (data[n / 2 - 1]+data[n / 2])/ 2.0;
    }
};

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);
    // int test_cases;
    // cin>>test_cases;
    // while(test_cases--)
// {    
    int n,d;
    cin>>n>>d;
    vector<int> vec;
    for(int i=0;i<n;i++)
    {
        int x;
        cin>>x;
        vec.push_back(x);
    }
    Multiset ms_window_k,ms_data;
    int answer=0;
    for(int i=0;i<n;i++)
    {
        if(i>0)
        ms_data.insert(vec[i-1]);
        if(i>=d)
        {
            double median1=ms_window_k.getMedian();
            double median2=ms_data.getMedian();
            if(vec[i]>=(median2+median1))
            {
                answer++;
            }
        }
        ms_window_k.insert(vec[i]);
        if(i>=d)
        {
            ms_window_k.erase(vec[i-d]);
        }
    }
    // cout<<endl;
    cout<<answer<<endl;
// }
    return 0;
}