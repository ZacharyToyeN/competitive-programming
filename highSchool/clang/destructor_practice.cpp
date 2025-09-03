#include <iostream>

using namespace std;

class VectorOfInts {
    private:
        int * contents;
        int size;
        int capacity;
    public:
        //should return true if append is successful, false otherwise
        bool append(int newVal) {
            return true;
        }

        bool setVal(int index, int newVal) {
            return true;
        }

        int getVal(int index){
            // should raise an exception if the index is invalid
            return 43;
        }

        VectorOfInts() {
            // initital size of underlying data array should be 4
            this->contents = new int[4];
            this->capacity = 4;
            this->size = 0;

            cout <<"constructor is running\n";
        }
        ~VectorOfInts() {
            cout << "destructor is running\n";
            delete [] this->contents;
        }
};

void pointerPlay() {
    VectorOfInts * x = new VectorOfInts();
    delete x;
    int * heapAllocatedArray = new int[64];
    delete [] heapAllocatedArray;
}


void shenanigans() {
    VectorOfInts x = VectorOfInts();
    cout<<"end of shenanigans\n";
}

int main() {
    cout <<"main function is running\n";
    pointerPlay();
    cout<<"end of main\n";



    return 0;
}