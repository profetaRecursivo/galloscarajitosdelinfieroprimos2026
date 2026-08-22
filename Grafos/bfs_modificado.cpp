//para cada vertice guardar los kk nodos 
//distintos con menor distancia al nodo u
//O((n+m)*kk)
signed main(){
    int n,m,k; cin>>n>>m>>k;
    //tenemos k sources 
    int kk; cin>>kk;
    //querremos las mejores kk distancias a cada nodo de distintas sources
    vector<vector<int>> g(n);
    vector<vector<pair<int, int>>> best(n);
    vector<unordered_set<int>> used(n);
    //nodo, tienda_origen, distancia
    queue<tuple<int, int ,int>> q;
    //leer los sources
    for(int i = 0; i < k; i++){
        int u; cin>>u; u--;
        best[u].push_back({0, u});
        used[u].insert(u);
        q.push({u, u, 0});
    }
    //leer aristas
    while(!q.empty()){
        auto [u, s, d] = q.front(); q.pop();
        for(auto &v: g[u]){
            int nd = d+1;
            if(used[v].count(s)) continue;
            if(best[v].size() == kk) continue;
            used[v].insert(s);
            best[v].push_back({nd, s});
            q.push({v, s, nd});
        }
    }

}