#ifndef NO_H
#define NO_H

class No {
    private: 
        int id;
    
    public:
        No(int id) {
            this->id = id;
        }

        int getId() {
            return id;
        }
};

#endif