class FrequencyTracker {
private:
    
    unordered_map<int,int>count;
    unordered_map<int,int>freqCount;
public:
    FrequencyTracker() {
        
    }
    
    void add(int number) {
        int oldFreq=count[number];
        if(oldFreq>0){
            freqCount[oldFreq]--;
            if(oldFreq==0){
                freqCount.erase(oldFreq);
            }
        }
        int newFreq=++count[number];
        freqCount[newFreq]++;
    }
    
    void deleteOne(int number) {
        if(count.find(number) == count.end() || count[number]==0){
            return;
        }
        int oldFreq=count[number];
        freqCount[oldFreq]--;
        if(freqCount[oldFreq]==0){
            freqCount.erase(oldFreq);
        }
        int newFreq=--count[number];
        if (newFreq > 0) {
            freqCount[newFreq]++;
        } else {
            count.erase(number); // Clean up number when its count drops to 0
        }
    }
    
    bool hasFrequency(int frequency) {
        return freqCount[frequency] > 0;
    }
};

/**
 * Your FrequencyTracker object will be instantiated and called as such:
 * FrequencyTracker* obj = new FrequencyTracker();
 * obj->add(number);
 * obj->deleteOne(number);
 * bool param_3 = obj->hasFrequency(frequency);
 */