#include <iostream> 
#include <queue>
#include <mutex>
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
std::mutex Frame_q_mutex;
void encode_one(std::queue<Frame*> &Frame_q){
    Frame* frame;

    {
        std::lock_guard<std::mutex> guard(Frame_q_mutex);
        if(Frame_q.empty()){
            return;
        }
        frame = Frame_q.front();
        Frame_q.pop();
    }

    std::cout<<"encode frame "<<frame->id_<<std::endl;
    delete frame;
}
void push_frame(Frame* frame){
    std::lock_guard<std::mutex> guard(Frame_q_mutex);
    Frame_q.push(frame);
}

int main(int argc, char const *argv[])
{
    push_frame(capture(1));
    push_frame(capture(2));
    push_frame(capture(3));
    encode_one(Frame_q);
    encode_one(Frame_q);
    encode_one(Frame_q);

    return 0;
}
