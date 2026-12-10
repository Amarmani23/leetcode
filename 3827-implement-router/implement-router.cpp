class Router {
private:
    int limit;
    queue<tuple<int,int,int>>q;
    unordered_set<long long>seen;
    unordered_map<int,vector<int>>destTimes;
    unordered_map<int,int>offset;
    long long encode(int s, int d, int t) {
        return ((long long)s << 47) | ((long long)d << 30) | t;
    }
public:

    Router(int memoryLimit):limit(memoryLimit) {}


    
    bool addPacket(int source, int destination, int timestamp) {
        long long key = encode(source, destination, timestamp);
        if (seen.count(key)) {
            return false;
        }
        if((int)q.size()==limit){
            forwardPacket();
        }
        seen.insert(key);
        q.emplace(source, destination, timestamp);
        destTimes[destination].push_back(timestamp);
        return true;
    }
    
    vector<int> forwardPacket() {
        if(q.empty()){
            return {};
        }
        auto [s, d, t] = q.front();
        q.pop();

        seen.erase(encode(s, d, t));
        offset[d]++;

        return {s, d, t};
    }
    
    int getCount(int destination, int startTime, int endTime) {
        if (!destTimes.count(destination)) {
            return 0;
        }

        const auto& times = destTimes[destination];
        int startIdx = offset[destination];

        auto low = lower_bound(times.begin() + startIdx, times.end(), startTime);
        auto high = upper_bound(times.begin() + startIdx, times.end(), endTime);

        return high - low;
    }
};

/**
 * Your Router object will be instantiated and called as such:
 * Router* obj = new Router(memoryLimit);
 * bool param_1 = obj->addPacket(source,destination,timestamp);
 * vector<int> param_2 = obj->forwardPacket();
 * int param_3 = obj->getCount(destination,startTime,endTime);
 */