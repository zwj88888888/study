#include <iostream> 
#include <queue>

class Frame
{
private:
    /* data */
public:
    int id_;
    Frame(int id):id_(id){
        std::cout<<"new frame "<<id<<std::endl;
    }
    ~Frame(){
        std::cout<<"delete frame "<<id_<<std::endl;
    }
};

Frame* capture(int id){
    return new Frame(id);
}


std::queue<Frame*> Frame_q;

void encode_one(std::queue<Frame*> &Frame_q){
    Frame* frame = Frame_q.front();
    std::cout<<"encode frame "<<frame->id_<<std::endl;
    Frame_q.pop();
    delete frame;
}

int main(int argc, char const *argv[])
{
    Frame_q.push(capture(1));
    Frame_q.push(capture(2));
    Frame_q.push(capture(3));
    encode_one(Frame_q);
    encode_one(Frame_q);
    encode_one(Frame_q);

    return 0;
}
