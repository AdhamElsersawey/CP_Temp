class union_find{
    vector<int> parent , rank;
    void link(int x ,int y){
        if (rank[x] > rank[y])
            swap(x,y);
 
        parent[x]=y;
        if (rank[x]==rank[y])rank[y]++;
    }
public:
    int forest = 0;
    int fined_set(int x){
        if (parent[x] == x)return x;
        return parent[x] = fined_set(parent[x]);
    }
    bool is_union_set(int x , int y){
        x = fined_set(x),y = fined_set(y);
        return x==y;
    }
    bool union_set(int x , int y){
        x = fined_set(x),y = fined_set(y);
        if (x != y){
            link(x,y);
            forest--;
        }
        return x!=y;
    }
    union_find(int n){
        parent = vector<int>(n) , rank = vector<int>(n);
        forest = n;
        for (int i = 0; i < n; ++i) {
            parent[i]=i; rank[i] = 1;
        }
    }
};

struct Edge{
    int u , v;
    int s;
    Edge(){}
    Edge(int u, int v, ll s) : u(u), v(v), s(s){}
    bool operator < (const Edge &other) const {
        return s < other.s;
    }
};