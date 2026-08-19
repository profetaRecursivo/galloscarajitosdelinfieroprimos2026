const int N = 2e5+10;
const int LOG = 22;
int col[N];
int tin[N], tout[N], up[N][LOG], timer;
vector<int> g[N], vt[N], nodes[N];

//dfs para calcular tin, tout y up
void dfs(int u, int p){
    tin[u] = timer++;
    up[u][0] = (p == -1? u:p);
    for(int j = 1; j < LOG; j++) up[u][j] = up[up[u][j-1]][j-1];
    for(auto v: g[u]){
        if(v == p) continue;
        dfs(v, u);
    }
    tout[u] = timer++;
}
//funcion para saber si u es ancestro de v
bool anc(int u, int v){
    return tin[u] <= tin[v] && tout[v] <= tout[u];
}
int lca(int u, int v){
    if(anc(u,v)) return u;
    if(anc(v,u)) return v;
    for(int j = LOG-1; j >= 0; j--){
        if(!anc(up[u][j], v)) u = up[u][j];
    }
    return up[u][0];
}

//VIRTUAL TREE se le pasa los nodos de un color y 
//devuelve los nodos del virtual tree
vector<int> build(vector<int> a){
    sort(a.begin(),a.end(),[](int x,int y){
        return tin[x] < tin[y];
    });
    int k = (int)a.size();
    for(int i = 0; i+1 < k; i++){
        a.push_back(lca(a[i], a[i+1]));
    }
    sort(a.begin(), a.end(), [](int x, int y){
        return tin[x] < tin[y];
    });
    a.erase(unique(a.begin(), a.end()), a.end());
    vector<int> st;
    for(auto u: a){
        while(st.size() && !anc(st.back(), u))
            st.pop_back();
        if(st.size()) vt[st.back()].push_back(u);
        
        st.push_back(u);
    }
    return a;
}
void solve(){
    int n; cin>>n;
    //leer los colores de los nodos y agruparlos
    for(int i = 0; i < n; i++){
        cin>>col[i]; col[i]--;
        nodes[col[i]].push_back(i);
    }
    //dfs para calcular tin, tout y up
    dfs(0,0);
    int ans = 0;
    for(int c = 0; c < n; c++){
        if(nodes[c].empty()) continue;
        //me devuelve los nodos del virtual tree
        vector<int> v = build(nodes[c]);
        for(int u : v){
            //procesar los nodos del virtual tree
            //ejemplo: contar la cantidad de nodos del color c en el subarbol
            //limpiar el virtual tree
            vt[u].clear();
        }
    } 
}
