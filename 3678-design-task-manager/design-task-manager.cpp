class TaskManager {
private:
    unordered_map<int,pair<int ,int>>taskMap;
    priority_queue<pair<int,int>>maxHeap;
public:
    TaskManager(vector<vector<int>>& tasks) {
        for(const auto &t:tasks){
            add(t[0],t[1],t[2]);
        } 
    }
    
    void add(int userId, int taskId, int priority) {
        taskMap[taskId]={userId,priority};
        maxHeap.push({priority,taskId});
    }
    
    void edit(int taskId, int newPriority) {
        taskMap[taskId].second=newPriority;
        maxHeap.push({newPriority,taskId});
    }
    
    void rmv(int taskId) {
        taskMap.erase(taskId);
    }
    
    int execTop() {
        while(!maxHeap.empty()){
            auto [priority,taskId]=maxHeap.top();
            maxHeap.pop();

            auto it=taskMap.find(taskId);
            if(it != taskMap.end() && it->second.second==priority){
                int userId=it->second.first;
                taskMap.erase(it);
                return userId;
            }
        }
        return -1;
    }
};

/**
 * Your TaskManager object will be instantiated and called as such:
 * TaskManager* obj = new TaskManager(tasks);
 * obj->add(userId,taskId,priority);
 * obj->edit(taskId,newPriority);
 * obj->rmv(taskId);
 * int param_4 = obj->execTop();
 */