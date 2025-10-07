#include<iostream>
#include<string>
#include <cstdlib> // for making the randomiser
using namespace std;
template <typename T> class deque
{
    private:
        struct LN
        {
            T val;
            LN* prev;
            LN* next;
            LN(T data)
            {
                val=data;
                prev=NULL;
                next=NULL;
            }
        };
        LN* start;
        LN* end;
        LN** arr; // dynamic array to store elements as we need;
        int sizer;
        int capacities;
        int front_idx; 
        int rear_idx;

    public:
        void resizer_capacities()
        {
            int old_cap = capacities;
            int new_capacities = (capacities == 0) ? 1 : capacities * 2;
            LN** new_arr = new LN*[new_capacities];

            if (arr != NULL && old_cap > 0) {
                for (int i = 0; i < sizer; i++)
                    new_arr[i] = arr[(front_idx + i) % old_cap];
            }

            delete[] arr;
            arr = new_arr;
            capacities = new_capacities;
            front_idx = 0;
            rear_idx = sizer;
        }

        deque()
        {
            start = NULL;
            end = NULL;
            sizer = 0;
            capacities = 0;
            arr = NULL;
            front_idx = 0;
            rear_idx = 0;
        }
        deque(int n)
        {
            start=NULL;
            end=NULL;
            sizer=n;
            capacities=n;
            front_idx = 0;
            rear_idx = n;
            arr=new LN*[capacities];
            for(int i=0;i<n;i++)
            {
                T default_val{};
                LN* new_LN=new LN(default_val);
                if(start==NULL)
                {
                    // its empty just assign to new node
                    start=new_LN;
                    end=new_LN;
                }
                else{
                    // move end pointer enough
                    end->next=new_LN;
                    new_LN->prev=end;
                    end=new_LN;
                }
                arr[i]=new_LN;
            }
        }
        deque(int n,T x)
        {
            start=NULL;
            end=NULL;
            sizer=n;
            for(int i=0;i<n;i++)
            {
                LN* new_LN=new LN(x);
                if(start==NULL)
                {
                    // its empty just assign to new node
                    start=new_LN;
                    end=new_LN;
                }
                else{
                    // move end pointer enough
                    end->next=new_LN;
                    new_LN->prev=end;
                    end=new_LN;
                }
            }
        }
        void push_back(T x)
        {
            if (sizer == capacities)
                resizer_capacities();

            if (arr == NULL) { // if first insertion
                capacities = 1;
                arr = new LN*[capacities];
            }

            LN* new_LN = new LN(x);

            if (start == NULL) {
                start = end = new_LN;
            } else {
                end->next = new_LN;
                new_LN->prev = end;
                end = new_LN;
            }

            arr[(front_idx + sizer) % capacities] = new_LN;
            sizer++;
        }

        void pop_back()
        {
            if (sizer == 0)
            {
                // cout << "pop_back not possible" << endl;
                return;
            }
            LN* old_LN = end;
            end = end->prev;
            if (end != NULL)
                end->next = NULL;
            else
                end = NULL;
            delete old_LN;
            sizer--;
            if (sizer == 0) {
                start = end = NULL;
                front_idx = 0;
                rear_idx = 0;
            }
        }

        void push_front(T x)
        {
            if (sizer == capacities)
                resizer_capacities();

            if (arr == NULL) { // allocate first time
                capacities = 1;
                arr = new LN*[capacities];
                front_idx = 0;
                rear_idx = 0;
            }

            // circular decrement
            front_idx = (front_idx - 1 + capacities) % capacities;

            LN* new_LN = new LN(x);

            if (sizer == 0) {
                start = end = new_LN;
            } else {
                new_LN->next = start;
                start->prev = new_LN;
                start = new_LN;
            }

            arr[front_idx] = new_LN;
            sizer++;
        }

        void pop_front()
        {
            if (sizer == 0) {
                // cout << "pop front is not possible" << endl;
                return;
            }

            LN* old_LN = arr[front_idx];
            start = start->next;

            if (start != NULL)
                start->prev = NULL;
            else
                end = NULL;

            delete old_LN;
            front_idx = (front_idx + 1) % capacities;
            sizer--;

            if (sizer == 0) {
                start = end = NULL;
                front_idx = 0;
                rear_idx = 0;
            }
        }

        T front()
        {
            if(start==NULL) // its empty we have to return default val of T 
            {
                T default_val{};
                return default_val;
            }
            else
            {
                return start->val;
            }
        }
        T back()
        {
            if(end==NULL)
            {
                T default_val{};
                return default_val;
            }
            else
            {
                return end->val;
            }
        }
        T& D(int n)
        {
            static T default_val{};
            n = (n >= 0) ? n : sizer + n; // handle negative index
            if (n < 0 || n >= sizer)
                return default_val;

            int idx = (front_idx + n) % capacities;
            return arr[idx]->val;
        }
        T& operator[](int n) 
        {
            return D(n);
        }
        bool empty()
        {
            return sizer==0;
        }
        int size()
        {
            return sizer;
        }
        void resize(int n)
        {
            if(sizer==n)
                return ;
            else if(sizer>n)
            {
                int r=sizer-n;
                while(r--)
                {
                    pop_back();
                }
            }
            else if(sizer<n)
            {
                int r=n-sizer;
                while(r--)
                {
                    T default_val{};
                    push_back(default_val);
                }
            }
        }
        void resize(int n,T d)
        {
            if(sizer==n)
                return ;
            else if(sizer>n)
            {
                int r=sizer-n;
                while(r--)
                {
                    pop_back();
                }
            }
            else if(sizer<n)
            {
                int r=n-sizer;
                while(r--)
                {
                    push_back(d);
                }
            }
        }
        void reserve(int n)
        {
            if(n<=capacities)
            {
                return ;
            }
            LN** new_arr=new LN*[n];
            for(int i=0;i<sizer;i++)
            {
                new_arr[i]=arr[i];
            }
            delete[] arr;
            arr=new_arr;
            capacities=n;
        }
        void shrink_to_fit()
        {
            if(sizer==capacities)
            {
                return ;
            }
            LN** new_arr=new LN*[sizer];
            for(int i=0;i<sizer;i++)
            {
                new_arr[i]=arr[i];
            }
            delete[] arr;
            arr=new_arr;
            capacities=sizer;
        }
        void clear()
        {
            while(sizer>0)
            {
                pop_back();
            }
        }
        int capacity()
        {
            return capacities;
        }
};

int main() {
    deque<int> dq;  // You can change T here if you want (e.g., deque<string>)
    int choice;

    // cout << "\n--- MENU DRIVEN PROGRAM FOR DEQUE IMPLEMENTATION ---\n";
    // cout << "(Based on question operations 0–18)\n";

    while (true) {
        // cout << "\n----------------------------------------\n";
        // cout << "0. Exit\n";
        // cout << "1. deque() - Initialize empty deque\n";
        // cout << "2. deque(n) - Initialize deque of length n (default values)\n";
        // cout << "3. deque(n, x) - Initialize deque of length n with value x\n";
        // cout << "4. push_back(x) - Add element at end\n";
        // cout << "5. pop_back() - Remove element from end\n";
        // cout << "6. push_front(x) - Add element at front\n";
        // cout << "7. pop_front() - Remove element from front\n";
        // cout << "8. front() - Get front element\n";
        // cout << "9. back() - Get back element\n";
        // cout << "10. D[n] - Get nth element\n";
        // cout << "11. empty() - Check if deque is empty\n";
        // cout << "12. size() - Get current size\n";
        // cout << "13. resize(n) - Resize deque with default values\n";
        // cout << "14. resize(n, d) - Resize deque with given value\n";
        // cout << "15. reserve(n) - Change capacity to n (if larger)\n";
        // cout << "16. shrink_to_fit() - Reduce capacity to size\n";
        // cout << "17. clear() - Clear deque\n";
        // cout << "18. capacity() - Get current capacity\n";
        // cout << "----------------------------------------\n";
        // cout << "Enter your choice: ";
        cin >> choice;

        if (choice == 0) {
            // cout << "Exiting program...\n";
            exit(0);  // specifically required
        }

        int n, x;

        switch (choice) {
            case 1: {
                dq = deque<int>();
                cout<<endl;
                // cout << "Initialized empty deque.\n";
                break;
            }

            case 2: {
                // cout << "Enter n: ";
                cin >> n;
                dq = deque<int>(n);
                cout<<endl;
                // cout << "Deque initialized with default values (size = " << n << ").\n";
                break;
            }

            case 3: {
                // cout << "Enter n and value x: ";
                cin >> n >> x;
                dq = deque<int>(n, x);
                cout<<endl;
                // cout << "Deque initialized with value " << x << " (size = " << n << ").\n";
                break;
            }

            case 4: {
                // cout << "Enter value to push_back: ";
                cin >> x;
                dq.push_back(x);
                // cout << "Pushed " << x << " at back.\n";
                cout<<endl;
                break;
            }

            case 5: {
                dq.pop_back();
                // cout << "Popped from back.\n";
                cout<<endl;
                break;
            }

            case 6: {
                // cout << "Enter value to push_front: ";
                cin >> x;
                dq.push_front(x);
                // cout << "Pushed " << x << " at front.\n";
                cout<<endl;
                break;
            }

            case 7: {
                dq.pop_front();
                // cout << "Popped from front.\n";
                cout<<endl;
                break;
            }

            case 8: {
                cout  << dq.front() << endl;
                break;
            }

            case 9: {
                cout  << dq.back() << endl;
                break;
            }

            case 10: {
                // cout << "Enter index n: ";
                cin >> n;
                cout << dq.D(n) << endl;
                break;
            }

            case 11: {
                cout << (dq.empty() ? "1\n" : "0\n");
                break;
            }

            case 12: {
                cout << dq.size() << endl;
                break;
            }

            case 13: {
                // cout << "Enter new size n: ";
                cin >> n;
                dq.resize(n);
                // cout << "Deque resized to " << n << " (default values filled).\n";
                cout<<endl;
                break;
            }

            case 14: {
                // cout << "Enter new size n and value d: ";
                cin >> n >> x;
                dq.resize(n, x);
                // cout << "Deque resized to " << n << " with value " << x << ".\n";
                cout<<endl;
                break;
            }

            case 15: {
                // cout << "Enter new capacity n: ";
                cin >> n;
                dq.reserve(n);
                // cout << "Capacity reserved to " << dq.capacity() << ".\n";
                cout<<endl;
                break;
            }

            case 16: {
                dq.shrink_to_fit();
                // cout << "Shrunk to fit. Capacity now " << dq.capacity() << ".\n";
                cout<<endl;
                break;
            }

            case 17: {
                dq.clear();
                // cout << "Deque cleared.\n";
                cout<<endl;
                break;
            }

            case 18: {
                cout <<  dq.capacity() << endl;
                break;
            }

            default:
                cout << "Invalid option! Try again.\n";
                break;
        }
    }

    return 0;
}
