// class AuctionSystem {
// private:
//     unordered_map<int,unordered_map<int,int>>bids;
//     unordered_map<int,priority_queue<pair<int,int>>>bidder;
// public:
//     AuctionSystem() {
        
//     }
    
//     void addBid(int userId, int itemId, int bidAmount) {
//         bids[itemId][userId]=bidAmount;
//         bidder[itemId].emplace(bidAmount,userId);
//     }
    
//     void updateBid(int userId, int itemId, int newAmount) {
//         addBid(userId,itemId,newAmount);
//     }
    
//     void removeBid(int userId, int itemId) {
//         bids[itemId].erase(userId);
//         if(bids[itemId].empty()){
//             bids.erase(itemId);
//         }
//     }
    
//     int getHighestBidder(int itemId) {
//         if(!bids.count(itemId) || !bidder.count(itemId)){
//             return -1;
//         }
//         auto& pq=bidder[itemId];
//         auto& itemBid=bids[itemId];
//         while(!pq.empty()){
//             auto [amount,userId]=pq.top();
//             auto it=itemBid.find(userId);
//             if(it != itemBid.end() && it->second ==amount){
//                 return userId;
//             }

//         }
//         return -1;
//     }
// };




class AuctionSystem {
private:
    // itemId -> {userId -> current bidAmount}
    unordered_map<int, unordered_map<int, int>> bids;
    
    // itemId -> max-heap of {bidAmount, userId}
    unordered_map<int, priority_queue<pair<int, int>>> bidders;

public:
    AuctionSystem() {}

    void addBid(int userId, int itemId, int bidAmount) {
        bids[itemId][userId] = bidAmount;
        bidders[itemId].emplace(bidAmount, userId);
    }

    void updateBid(int userId, int itemId, int newAmount) {
        // Updating works identically to adding/replacing a bid
        addBid(userId, itemId, newAmount);
    }

    void removeBid(int userId, int itemId) {
        bids[itemId].erase(userId);
        if (bids[itemId].empty()) {
            bids.erase(itemId);
        }
    }

    int getHighestBidder(int itemId) {
        if (!bids.count(itemId) || !bidders.count(itemId)) {
            return -1;
        }

        auto& pq = bidders[itemId];
        auto& itemBids = bids[itemId];

        while (!pq.empty()) {
            auto [amount, user] = pq.top();
            auto it = itemBids.find(user);
            
            // Valid only if the user still has an active bid on this item matching the heap's amount
            if (it != itemBids.end() && it->second == amount) {
                return user;
            }
            pq.pop(); // Discard stale or removed bid
        }

        return -1;
    }
};


/**
 * Your AuctionSystem object will be instantiated and called as such:
 * AuctionSystem* obj = new AuctionSystem();
 * obj->addBid(userId,itemId,bidAmount);
 * obj->updateBid(userId,itemId,newAmount);
 * obj->removeBid(userId,itemId);
 * int param_4 = obj->getHighestBidder(itemId);
 */