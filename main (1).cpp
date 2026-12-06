#include <iostream>
#include <utility>
using namespace std;

//UniquePtr
template <typename T>
class UniquePtr
{
private:
    T* ptr;
public:
    UniquePtr(T* p = nullptr)
    {
        ptr = p;
    }
    ~UniquePtr()
    {
        delete ptr;
    }
    UniquePtr(const UniquePtr& obj) = delete;
    UniquePtr& operator=(const UniquePtr& obj) = delete;
    
    UniquePtr(UniquePtr&& obj)
    {
        ptr = obj.ptr;
        obj.ptr = nullptr;
    }

    UniquePtr& operator=(UniquePtr&& obj)
    {
        if (this != &obj)
        {
            delete ptr;
            ptr = obj.ptr;
            obj.ptr = nullptr;
        }
        return *this;
    }

    T* get()
    {
        return ptr;
    }
    
    T& operator*()
    {
        return *ptr;
    }
    
    T* operator->()
    {
        return ptr;
    }

    void reset()
    {
        delete ptr;
        ptr = nullptr;
    }
};

//SharedPtr
template <typename T>
class SharedPtr
{
private:
    T* ptr;
    int* count;
public:
    SharedPtr(T* p = nullptr)
    {
        ptr = p;
        if (ptr != nullptr)
        {
            count = new int(1);
        }
        else
        {
            count = nullptr;
        }
    }

    ~SharedPtr()
    {
        reset();
    }

    SharedPtr(const SharedPtr& obj)
    {
        ptr = obj.ptr;
        count = obj.count;
        if (count != nullptr)
        {
            (*count)++;
        }
    }

    SharedPtr& operator=(const SharedPtr& obj)
    {
        if (this != &obj)
        {
            reset();
            ptr = obj.ptr;
            count = obj.count;

            if (count != nullptr)
            {
                (*count)++;
            }
        }
        return *this;
    }

    T* get()
    {
        return ptr;
    }

    T& operator*()
    {
        return *ptr;
    }

    T* operator->()
    {
        return ptr;
    }

    int use_count()
    {
        if (count != nullptr)
        {
            return *count;
        }
        return 0;
    }

    void reset()
    {
        if (count != nullptr)
        {
            (*count)--;
            if (*count == 0)
            {
                delete ptr;
                delete count;
            }
        }
        ptr = nullptr;
        count = nullptr;
    }
};

int main()
{
    cout << "UniquePtr" << endl;

    UniquePtr<int> up1(new int(10));

    cout << "Value of up1 = " << *up1 << endl;

    UniquePtr<int> up2 = move(up1);

    cout << "Value of up2 = " << *up2 << endl;

    if (up1.get() == nullptr)
    {
        cout << "up1 is empty" << endl;
    }
    up2.reset();

    cout << endl;
    cout << "SharedPtr" << endl;

    SharedPtr<int> ptr1(new int(100));

    SharedPtr<int> ptr2 = ptr1;
    SharedPtr<int> ptr3 = ptr1;

    cout << *ptr1 << endl;
    cout << *ptr2 << endl;
    cout << *ptr3 << endl;

    *ptr1 = 1000;

    cout << *ptr1 << endl;
    cout << *ptr2 << endl;
    cout << *ptr3 << endl;

    cout << "Count = " << ptr1.use_count() << endl;
    ptr1.reset();
    cout << "Count = " << ptr2.use_count() << endl;
    ptr2.reset();
    cout << "Count = " << ptr3.use_count() << endl;
    ptr3.reset();
    cout << "Count = " << ptr3.use_count() << endl;

    return 0;
}
