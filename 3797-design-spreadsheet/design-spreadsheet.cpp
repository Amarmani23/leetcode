class Spreadsheet {
private:
    unordered_map<string,int>cells;

    int parseOperand(const string &token){
        if(isdigit(token[0])){
            return stoi(token);
        }
        auto it=cells.find(token);
        return it != cells.end() ? it->second : 0;
    }
public:
    Spreadsheet(int rows) {
        
    }
    
    void setCell(string cell, int value) {
        cells[cell]=value;
    }
    
    void resetCell(string cell) {
        cells.erase(cell);
    }
    
    int getValue(string formula) {
        size_t plusPos=formula.find('+');
        string left=formula.substr(1,plusPos-1);
        string right=formula.substr(plusPos+1);
        return parseOperand(left)+parseOperand(right);
    }
};

/**
 * Your Spreadsheet object will be instantiated and called as such:
 * Spreadsheet* obj = new Spreadsheet(rows);
 * obj->setCell(cell,value);
 * obj->resetCell(cell);
 * int param_3 = obj->getValue(formula);
 */