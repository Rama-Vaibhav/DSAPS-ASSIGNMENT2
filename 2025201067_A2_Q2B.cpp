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

struct Pair {
    int value;
    int index;
};

class MaxPriorityQueue_Pair {
    vector<Pair> heap;

    void heapify_up(int idx) {
        if (idx == 0) return;
        int parent = (idx - 1) / 2;
        if (heap[idx].value > heap[parent].value) {
            swap(heap[idx], heap[parent]);
            heapify_up(parent);
        }
    }
    void heapify_down(int idx) {
        int largest = idx;
        int left = 2*idx+1;
        int right= 2*idx+2;
        int n = heap.size();
        if (left<n && heap[left].value>heap[largest].value) largest=left;
        if (right<n && heap[right].value>heap[largest].value) largest=right;
        if (largest!=idx) {
            swap(heap[idx], heap[largest]);
            heapify_down(largest);
        }
    }
public:
    void push(Pair p){heap.push_back(p);heapify_up(heap.size()-1);}
    Pair top(){ if(heap.empty()) throw runtime_error("empty"); return heap[0];}
    void pop(){ if(heap.empty()) throw runtime_error("empty"); heap[0]=heap.back();heap.pop_back(); if(!heap.empty()) heapify_down(0);}
    bool empty(){return heap.empty();}
    int size(){return heap.size();}
};

class MinPriorityQueue_pair {
    vector<Pair> heap;
    void heapify_up(int idx){
        if(idx==0) return;
        int parent=(idx-1)/2;
        if(heap[idx].value<heap[parent].value){
            swap(heap[idx],heap[parent]);
            heapify_up(parent);
        }
    }
    void heapify_down(int idx){
        int smallest=idx;
        int left=2*idx+1;
        int right=2*idx+2;
        int n=heap.size();
        if(left<n && heap[left].value<heap[smallest].value) smallest=left;
        if(right<n && heap[right].value<heap[smallest].value) smallest=right;
        if(smallest!=idx){
            swap(heap[idx],heap[smallest]);
            heapify_down(smallest);
        }
    }
public:
    void push(Pair p){heap.push_back(p);heapify_up(heap.size()-1);}
    Pair top(){ if(heap.empty()) throw runtime_error("empty"); return heap[0];}
    void pop(){ if(heap.empty()) throw runtime_error("empty"); heap[0]=heap.back();heap.pop_back(); if(!heap.empty()) heapify_down(0);}
    bool empty(){return heap.empty();}
    int size(){return heap.size();}
};

vector<double> sliding_median(vector<int>& sales,int d)
{
   vector<double> result;
   MaxPriorityQueue_Pair maxH; // Lower Half
   MinPriorityQueue_pair minH; // Upper Half
   int temp=0; // no of maxH
   for(int i=0;i<sales.size();i++)
   {
        if(temp<(d+1)/2)
        {
            minH.push({sales[i],i});
            maxH.push(minH.top());
            minH.pop();
            temp++;
        }
        else
        {
            maxH.push({sales[i],i});
            minH.push(maxH.top());
            maxH.pop();
        }

        // removing outdated from top
        while(!maxH.empty() && maxH.top().index<=i-d)
        maxH.pop();
        while(!minH.empty() && minH.top().index<=i-d)
        minH.pop();

        if(i>=d-1)
        {
            if(d & 1)
            {
                result.push_back((double)maxH.top().value);
            }
            else
            {
                result.push_back(((double)maxH.top().value+(double)minH.top().value)/2.0);
            }

            if(sales[i-d+1]<=maxH.top().value)
            temp--;
        }
   }
   return result;
}
vector<double> running_median(vector<int>& sales)
{
    MaxPriorityQueue left;   // max heap for lower half
    MinPriorityQueue right;  // min heap for upper half
    vector<double> answer;

    left.push(sales[0]);
    answer.push_back((double)sales[0]);

    for(int i=1;i<sales.size();i++)
    {
        int num = sales[i];

        if(num <= left.top())
            left.push(num);
        else
            right.push(num);

        // rebalance
        if(left.size() > right.size()+1) {
            right.push(left.top());
            left.pop();
        } else if(right.size() > left.size()) {
            left.push(right.top());
            right.pop();
        }

        // compute median
        if(left.size() == right.size())
            answer.push_back((left.top()+right.top())/2.0);
        else
            answer.push_back((double)left.top());
    }

    return answer;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);
    int rewards=0;
    int n,d;
    cin>>n>>d;
    vector<int> sales;
    for(int i=0;i<n;i++)
    {
        int temp;
        cin>>temp;
        sales.push_back(temp);
    }
    vector<double> vec1=sliding_median(sales,d);
    vector<double> vec2=running_median(sales);
    for(int i=d;i<n;i++)
    {
        double temp2=(vec1[i-d]+vec2[i-1]);
       if((double)sales[i]>=temp2)
       {
            rewards++;
       } 
    }
    cout<<rewards<<endl;
    return 0;
}