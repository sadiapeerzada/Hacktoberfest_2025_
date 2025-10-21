// hld.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

#define MAXN 200005
#define MAXE (2*(MAXN))

/* adjacency using edge lists */
int head[MAXN], to[MAXE], nxt[MAXE], ecnt = 0;
void add_edge(int u, int v){
    to[ecnt] = v; nxt[ecnt] = head[u]; head[u] = ecnt++;
}

/* tree / HLD arrays */
int parent[MAXN], depthArr[MAXN], heavy[MAXN], sz[MAXN];
int headChain[MAXN], pos[MAXN], curPos = 0;
long long val[MAXN];         // node values
long long baseArr[MAXN];     // values in segtree order

/* segment tree (range sum) */
long long seg[4*MAXN];
int N; // number of nodes

/* DFS to compute sizes and heavy child */
int dfs(int u, int p){
    parent[u] = p;
    depthArr[u] = (p == -1 ? 0 : depthArr[p] + 1);
    sz[u] = 1;
    int maxSize = 0;
    heavy[u] = -1;
    for(int e = head[u]; e != -1; e = nxt[e]){
        int v = to[e];
        if(v == p) continue;
        int s = dfs(v, u);
        if(s > maxSize){
            maxSize = s;
            heavy[u] = v;
        }
        sz[u] += s;
    }
    return sz[u];
}

/* decompose: assign head of chain and positions */
void decompose(int u, int h){
    headChain[u] = h;
    pos[u] = curPos;
    baseArr[curPos] = val[u];
    curPos++;
    if(heavy[u] != -1){
        decompose(heavy[u], h);
    }
    for(int e = head[u]; e != -1; e = nxt[e]){
        int v = to[e];
        if(v == parent[u] || v == heavy[u]) continue;
        decompose(v, v);
    }
}

/* Segment tree functions */
void build_seg(int idx, int l, int r){
    if(l == r){
        seg[idx] = baseArr[l];
        return;
    }
    int mid = (l + r) >> 1;
    build_seg(idx<<1, l, mid);
    build_seg(idx<<1|1, mid+1, r);
    seg[idx] = seg[idx<<1] + seg[idx<<1|1];
}
void seg_update(int idx, int l, int r, int posi, long long value){
    if(l == r){
        seg[idx] = value;
        return;
    }
    int mid = (l + r) >> 1;
    if(posi <= mid) seg_update(idx<<1, l, mid, posi, value);
    else seg_update(idx<<1|1, mid+1, r, posi, value);
    seg[idx] = seg[idx<<1] + seg[idx<<1|1];
}
long long seg_query(int idx, int l, int r, int ql, int qr){
    if(ql > r || qr < l) return 0;
    if(ql <= l && r <= qr) return seg[idx];
    int mid = (l + r) >> 1;
    return seg_query(idx<<1, l, mid, ql, qr) + seg_query(idx<<1|1, mid+1, r, ql, qr);
}

/* Query path u..v (sum) using HLD decomposition */
long long query_path(int u, int v){
    long long res = 0;
    while(headChain[u] != headChain[v]){
        if(depthArr[headChain[u]] < depthArr[headChain[v]]) {
            int tmp = u; u = v; v = tmp;
        }
        int h = headChain[u];
        int start = pos[h], end = pos[u];
        res += seg_query(1, 0, N-1, start, end);
        u = parent[h];
    }
    // now same chain
    if(depthArr[u] > depthArr[v]) {
        int tmp = u; u = v; v = tmp;
    }
    // u is lca, query pos[u] .. pos[v]
    res += seg_query(1, 0, N-1, pos[u], pos[v]);
    return res;
}

/* Update node u to newValue */
void update_node(int u, long long newValue){
    seg_update(1, 0, N-1, pos[u], newValue);
}

/* main and IO */
int main(){
    int n;
    if(scanf("%d", &n)!=1) return 0;
    N = n;
    for(int i=1;i<=n;i++){
        head[i] = -1;
    }
    ecnt = 0;
    for(int i=0;i<n-1;i++){
        int u,v; scanf("%d %d",&u,&v);
        add_edge(u, v);
        add_edge(v, u);
    }
    for(int i=1;i<=n;i++){
        long long x; scanf("%lld", &x);
        val[i] = x;
    }

    dfs(1, -1);
    curPos = 0;
    decompose(1, 1);
    build_seg(1, 0, N-1);

    int q; scanf("%d", &q);
    while(q--){
        char type;
        if(scanf(" %c", &type)!=1) break;
        if(type == 'Q'){ // Query path
            int u,v; scanf("%d %d",&u,&v);
            long long ans = query_path(u, v);
            printf("%lld\n", ans);
        } else if(type == 'U'){ // Update node
            int u; long long x; scanf("%d %lld",&u,&x);
            update_node(u, x);
        } else {
            // ignore unknown
            char line[256];
            fgets(line, sizeof(line), stdin);
        }
    }
    return 0;
}
