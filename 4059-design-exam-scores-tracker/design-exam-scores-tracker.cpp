class ExamTracker {
private:
    vector<int>times;
    vector<long long>prefixSum;

public:
    ExamTracker() {
        times.push_back(0);
        prefixSum.push_back(0LL);
    }
    
    void record(int time, int score) {
        times.push_back(time);
        prefixSum.push_back(prefixSum.back()+score);
    }
    
    long long totalScore(int startTime, int endTime) {
        int lftIdx=lower_bound(times.begin(),times.end(),startTime)-times.begin()-1;
        int rightIdx=upper_bound(times.begin(),times.end(),endTime)-times.begin()-1;
        return prefixSum[rightIdx]-prefixSum[lftIdx];
    }
};

/**
 * Your ExamTracker object will be instantiated and called as such:
 * ExamTracker* obj = new ExamTracker();
 * obj->record(time,score);
 * long long param_2 = obj->totalScore(startTime,endTime);
 */