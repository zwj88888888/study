#include <iostream> 
#include <queue>
#include <mutex>
#include <memory>
#include <utility>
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

std::unique_ptr<Frame> capture(int id){
    return std::make_unique<Frame>(id);
}


std::queue<std::unique_ptr<Frame>> Frame_q;
std::mutex Frame_q_mutex;
void encode_one(std::queue<std::unique_ptr<Frame>> &Frame_q){
    std::unique_ptr<Frame> frame;

    {
        std::lock_guard<std::mutex> guard(Frame_q_mutex);
        if(Frame_q.empty()){
            return;
        }
        frame = std::move(Frame_q.front());
        Frame_q.pop();
    }

    std::cout<<"encode frame "<<frame->id_<<std::endl;
}
void push_frame(std::unique_ptr<Frame> frame){
    std::lock_guard<std::mutex> guard(Frame_q_mutex);
    Frame_q.push(std::move(frame));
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
