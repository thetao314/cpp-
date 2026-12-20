#pragma once
#include <algorithm>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <queue>
#include <sstream>
#include <string>
#include <vector>
using namespace std;

struct Grid {
    int rows=0, cols=0, start=0, goal=0;
    vector<string> cells;
    bool inside(int r,int c) const {
        return r>=0 && r<rows && c>=0 && c<cols;
    }
    int distance(int a,int b) const {
        return abs(a/cols-b/cols)+abs(a%cols-b%cols);
    }
    vector<int> neighbors(int p) const {
        const int dr[]={-1,0,1,0}, dc[]={0,1,0,-1};
        vector<int> out;
        for(int i=0;i<4;i++){
            int r=p/cols+dr[i], c=p%cols+dc[i];
            if(inside(r,c) && cells[r][c]=='.') out.push_back(r*cols+c);
        }
        return out;
    }
    // 在临时对象中解析，失败时保留原地图
    bool load(string file){
        ifstream in(file);
        Grid t;
        int a,b,x,y;
        if(!(in>>t.rows>>t.cols>>a>>b>>x>>y) || t.rows<1 || t.rows>40 ||
           t.cols<1 || t.cols>60 || a<1 || b<1 || x<1 || y<1 ||
           !t.inside(a-1,b-1) || !t.inside(x-1,y-1)) return false;
        string line;
        for(int i=0;i<t.rows;i++){
            if(!(in>>line) || int(line.size())!=t.cols ||
               line.find_first_not_of(".#")!=string::npos) return false;
            t.cells.push_back(line);
        }
        if(in>>line || t.cells[a-1][b-1]!='.' || t.cells[x-1][y-1]!='.') return false;
        t.start=(a-1)*t.cols+b-1;
        t.goal=(x-1)*t.cols+y-1;
        *this=t;
        return true;
    }
    void write(ostream& out) const {
        out<<rows<<" "<<cols<<"\n"<<start/cols+1<<" "<<start%cols+1<<" "
           <<goal/cols+1<<" "<<goal%cols+1<<"\n";
        for(auto row:cells) out<<row<<"\n";
    }
};

struct Result {
    vector<int> path;
    int expanded=0;
    int steps() const {return int(path.size())-1;}
};
struct Node {
    int id,g,h;
    // 小 f 优先，同分选更接近终点者，再按编号
    bool operator<(const Node& b) const {
        if(g+h!=b.g+b.h) return g+h>b.g+b.h;
        if(h!=b.h) return h>b.h;
        return id>b.id;
    }
};
inline Result searchPath(const Grid& m,bool heuristic=true){
    Result ans;
    vector<int> cost(m.rows*m.cols,1000000), parent(cost.size(),-1);
    priority_queue<Node> open;
    cost[m.start]=0;
    open.push({m.start,0,heuristic?m.distance(m.start,m.goal):0});
    while(!open.empty()){
        Node u=open.top();
        open.pop();
        if(u.g!=cost[u.id]) continue; // 跳过已被更短路径替代的记录
        ++ans.expanded;
        if(u.id==m.goal){
            for(int p=m.goal;p!=-1;p=parent[p]) ans.path.push_back(p);
            reverse(ans.path.begin(),ans.path.end());
            break;
        }
        for(int v:m.neighbors(u.id)){
            if(u.g+1>=cost[v]) continue;
            cost[v]=u.g+1;
            parent[v]=u.id;
            open.push({v,cost[v],heuristic?m.distance(v,m.goal):0});
        }
    }
    return ans;
}
// 单位边权下，按层访问得到最少步数
inline int bfs(const Grid& m,int& count){
    vector<int> d(m.rows*m.cols,-1);
    queue<int> q;
    count=0;
    q.push(m.start);
    d[m.start]=0;
    while(!q.empty()){
        int u=q.front();
        q.pop();
        ++count;
        if(u==m.goal) return d[u];
        for(int v:m.neighbors(u)) if(d[v]<0){
            d[v]=d[u]+1;
            q.push(v);
        }
    }
    return -1;
}
inline bool valid(const Grid& m,const Result& a,int expected){
    if(a.steps()!=expected) return false;
    if(a.path.empty()) return expected==-1;
    if(a.path.front()!=m.start || a.path.back()!=m.goal) return false;
    int prev=-1;
    for(int p:a.path){
        if(p<0 || p>=m.rows*m.cols || m.cells[p/m.cols][p%m.cols]!='.' ||
           (prev!=-1 && m.distance(prev,p)!=1)) return false;
        prev=p;
    }
    return true;
}

