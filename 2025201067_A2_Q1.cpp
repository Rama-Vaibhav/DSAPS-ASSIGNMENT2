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
                cout << "pop_back not possible" << endl;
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
                cout << "pop front is not possible" << endl;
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
template <typename T> class randomized_queue
{
    private:
        deque<T> dq;
    public:
        void enqueue(T x)
        {
            dq.push_back(x);
        }
        T dequeue()
        {
            // we need constant time O(1)< amortized time same same no different O(1+)
            // the idea is storing the value of whatever value we get through rand at last and popping it back and the one with last is stored into the idx which we get through rand
             if(dq.size() == 0)
            {       
                throw runtime_error("Deque is empty. Cannot dequeue."); // Proper exception
            }
    
            T answer;
            if(dq.size()==1)
            {
                answer=dq.D(0);
                dq.pop_back();
                return answer;
            }
            else 
            {
                int index=rand()%dq.size();
                if(index!=dq.size()-1)
                {
                    T temp=dq.D(index);
                    dq.D(index)=dq.D(dq.size()-1);
                    dq.D(dq.size()-1)=temp;                
                }
                answer=dq.D(dq.size()-1);
                dq.pop_back();
                return answer;
            }
        }
        T sample()
        {
            if(dq.empty())
            {
                return T{};
            }
            int index=rand()%dq.size();
            return dq.D(index);
        }
};

int main()
{
    randomized_queue<string> rq;
    int option;
    string input; // handles all types 
    while(true)
    {
       cout<<"Choose an option \n 1. Enqueue \n 2.Dequeue \n 3. Sample"<<endl;
       cout<<"if u want to exit please enter 0"<<endl;
       cin>>option;      
       bool EXIT_FLAG=false;
       switch (option)
       {
        case 0:
        EXIT_FLAG=true;
        break;
        case 1 :
        cout<<"Enter Enqueue value: ";
        cin>>input;
        rq.enqueue(input);
        break;
        case 2:
        input=rq.dequeue();
        cout<<"Dequeue value: "<<input<<endl;
        break;
        case 3:
        input=rq.sample();
        cout<<"Sample value: "<<input<<endl;
        break;
        default:
        break;
       } 
       if(EXIT_FLAG)
       {
            exit(0);
            // they specifically told to end with exit 0
       }

    }
    return 0;
}