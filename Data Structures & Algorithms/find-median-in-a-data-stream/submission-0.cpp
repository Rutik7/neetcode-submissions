class MedianFinder {
    //left maxheap
    priority_queue<int> maxheap;

    // right minheap
    priority_queue<int , vector<int> , greater<int> > minheap;
public:
    MedianFinder() {
        
    }
    
    void addNum(int num) {
        // step 1 always push into maxHeap first then pop the top and push it into minheap
        maxheap.push(num);
        int temp = maxheap.top();
        maxheap.pop();
        minheap.push(temp);

        // step 2 : check the size 
        if(minheap.size() > maxheap.size())
        {
            maxheap.push(minheap.top());
            minheap.pop();

        }

    }
    
    double findMedian() {
        if(maxheap.size() > minheap.size()) // odd
        {
            return maxheap.top();
        }
        else
        {
            return (maxheap.top() + minheap.top()) / 2.0;
        }
    }
};

/**
 * Your MedianFinder object will be instantiated and called as such:
 * MedianFinder* obj = new MedianFinder();
 * obj->addNum(num);
 * double param_2 = obj->findMedian();
 */