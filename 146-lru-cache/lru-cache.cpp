class List{
public:
    int key;
    int value;
    List* next;
    List* prev;
    List(int key,int value){
        this->key=key;
        this->value=value;
        next=NULL;
        prev=NULL;
    }
    
};
class LRUCache {
public:
    int capacity;
    List* head=new List(-1,-1);
    List* tail=new List(-1,-1);
    map<int,List*>mp;
    LRUCache(int capacity) {
        this->capacity=capacity;
        head->next=tail;
        tail->prev=head;
    }
    void remove(List* l){
        int k=l->key;
        int v=l->value;
        mp.erase(k);
        l->prev->next=l->next;
        l->next->prev=l->prev;
        l->next=NULL;
        l->prev=NULL;
        delete l;

    }
    void addFront(int key,int value){
        List* l=new List(key,value);
        List* second= head->next;
        second->prev=l;
        head->next=l;
        l->prev=head;
        l->next=second;
        mp[key]=l;

    }


    
    int get(int key) {
        if(mp.find(key)!=mp.end()){
            int v=mp[key]->value;
            remove(mp[key]);
            addFront(key,v);
            return mp[key]->value;

        }
        return -1;
        
    }
    
    void put(int key, int value) {
        if(mp.find(key)!=mp.end()){
            
            remove(mp[key]);
            addFront(key,value);

        }
        else{
            if(mp.size()==capacity){
                List* lastSecond=tail->prev;
                remove(lastSecond);
                addFront(key,value);
            }
            else{
                addFront(key,value);
            }
        }
    }
};

/**
 * Your LRUCache object will be instantiated and called as such:
 * LRUCache* obj = new LRUCache(capacity);
 * int param_1 = obj->get(key);
 * obj->put(key,value);
 */