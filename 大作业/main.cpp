#include "route.h"
#ifdef _WIN32
#include <windows.h>
#endif
#include <iomanip>
#include <random>
#include <deque>
#include <cstdio>

void display(const Grid& m,ostream& out){
    Result a=searchPath(m), dj=searchPath(m,false);
    int count;
    int d=bfs(m,count);
    auto board=m.cells;
    for(int p:a.path) board[p/m.cols][p%m.cols]='*';
    board[m.start/m.cols][m.start%m.cols]='S';
    board[m.goal/m.cols][m.goal%m.cols]=m.start==m.goal?'B':'T';
    out<<"    ";
    for(int j=1;j<=m.cols;j++) out<<j%10<<" ";
    out<<"\n";
    for(int i=0;i<m.rows;i++){
        out<<setw(3)<<i+1<<" ";
        for(char c:board[i]) out<<c<<" ";
        out<<"\n";
    }
    out<<"S 起点  T 终点  B 起终点重合  # 障碍  * 路线  . 空地\n";
    if(a.path.empty()) out<<"终点不可达";
    else out<<"最短步数 "<<a.steps();
    out<<" | 搜索节点 A* "<<a.expanded<<" / Dijkstra "<<dj.expanded<<" / BFS "<<count
       <<" | 核验 "<<((valid(m,a,d) && valid(m,dj,d))?"通过":"失败")<<"\n";
    for(int p:a.path) out<<"("<<p/m.cols+1<<","<<p%m.cols+1<<") ";
    out<<"\n";
}
int tests(){
    string names[]={"open","detour","channel","blocked","same","campus"};
    int expected[]={6,8,10,-1,0,-2};
    Grid m;
    cout<<"case steps A* Dijkstra BFS\n";
    for(int i=0;i<6;i++){
        if(!m.load("data/"+names[i]+".txt")) return 1;
        Result a=searchPath(m), dj=searchPath(m,false);
        int n,d=bfs(m,n);
        cout<<names[i]<<" "<<a.steps()<<" "<<a.expanded<<" "<<dj.expanded<<" "<<n<<"\n";
        if(!(valid(m,a,d) && valid(m,dj,d)) || (i<5 && d!=expected[i])) return 2;
    }
    mt19937 rng(2026);
    for(int k=0;k<500;k++){
        for(auto& row:m.cells) for(char& c:row) c=rng()%100<30?'#':'.';
        m.cells[m.start/m.cols][m.start%m.cols]='.';
        m.cells[m.goal/m.cols][m.goal%m.cols]='.';
        int count;
        int d=bfs(m,count);
        if(!valid(m,searchPath(m),d) || !valid(m,searchPath(m,false),d)) return 3;
    }
    cout<<"PASS 6 files + 500 random grids\n";
    return 0;
}
bool numbers(string line,vector<int>& v){
    istringstream in(line);
    int x;
    while(in>>ws && !in.eof()){
        if(!(in>>x)) return false;
        v.push_back(x);
    }
    return !v.empty();
}
int main(int argc,char** argv){
#ifdef _WIN32
    SetConsoleOutputCP(65001);
#endif
    if(argc>1 && string(argv[1])=="--test") return tests();
    Grid m;
    if(!m.load("data/campus.txt")){
        cout<<"示例缺失或损坏，启用空地图。\n";
        m={5,5,0,24,vector<string>(5,".....")};
    }
    string files[]={"campus","open","detour","channel","blocked","same"};
    cout<<"校园配送机器人 | A* 路线规划\n";
    deque<Grid> history;
    bool refresh=true;
    for(string line;;){
        if(refresh) display(m,cout);
        refresh=false;
        cout<<"\n1 起点  2 终点  3 设障  4 清障（编号 行 列，如 3 2 3）\n"
            <<"5 保存地图与结果  6 读档  7 重算  8 新建（8 行数 列数）  0 退出\n"
            <<"9 示例编号（0 校园 1 空地 2 绕行 3 通道 4 封闭 5 重合）如 9 2\n10 撤销 | 5 和 6 后可加档位 1~3，默认 1\n> ";
        if(!getline(cin,line)) break;
        vector<int> v;
        if(!numbers(line,v)){cout<<"请输入整数指令。\n";continue;}
        int op=v[0];
        if(v.size()==1 && op==10){
            if(history.empty()){cout<<"没有可撤销的操作。\n";continue;}
            m=history.back();
            history.pop_back();
            refresh=true;
            continue;
        }
        Grid before=m;
        string suffix="";
        if((op==5 || op==6) && v.size()==2 && v[1]>=1 && v[1]<=3){
            if(v[1]>1) suffix=string(1,char('0'+v[1]));
            v.pop_back();
        }
        string save="saved"+suffix+".txt", report="result"+suffix+".txt";
        if(v.size()==1 && op==0) break;
        if(v.size()==3 && op>=1 && op<=4){
            if(v[1]<1 || v[2]<1 || !m.inside(v[1]-1,v[2]-1)){
                cout<<"坐标越界。\n";continue;
            }
            int r=v[1]-1,c=v[2]-1,p=r*m.cols+c;
            char& cell=m.cells[r][c];
            if((op<=2 && cell=='#') || (op==3 && (p==m.start || p==m.goal))){
                cout<<"端点与障碍冲突。\n";continue;
            }
            if(op==1) m.start=p;
            else if(op==2) m.goal=p;
            else cell=op==3?'#':'.';
        }else if(v.size()==3 && op==8 && v[1]>=1 && v[1]<=40 && v[2]>=1 && v[2]<=60){
            m={v[1],v[2],0,v[1]*v[2]-1,vector<string>(v[1],string(v[2],'.'))};
        }else if(v.size()==1 && op==5){
            ofstream mapFile(save+".tmp"),log(report+".tmp");
            m.write(mapFile);
            m.write(log);
            display(m,log);
            mapFile.close();
            log.close();
            if(!mapFile || !log){cout<<"临时文件写入失败。\n";continue;}
            auto commit=[](string name){
#ifdef _WIN32
                return MoveFileExA((name+".tmp").c_str(),name.c_str(),MOVEFILE_REPLACE_EXISTING)!=0;
#else
                return rename((name+".tmp").c_str(),name.c_str())==0;
#endif
            };
            if(!commit(save)){cout<<"地图保存失败。\n";continue;}
            cout<<(commit(report)?"已保存 "+save+" 和 "+report:"地图已保存，结果文件更新失败。")<<"\n";
            continue;
        }else if((v.size()==1 && op==6) || (v.size()==2 && op==9 && v[1]>=0 && v[1]<6)){
            if(!m.load(op==6?save:"data/"+files[v[1]]+".txt")){
                cout<<"文件不存在或格式错误，已保留当前地图。\n";continue;
            }
        }else if(v.size()!=1 || op!=7){
            cout<<"指令或参数错误，地图范围 1~40 行、1~60 列。\n";continue;
        }
        if(before.cells!=m.cells || before.start!=m.start || before.goal!=m.goal){
            if(history.size()==30) history.pop_front();
            history.push_back(before);
        }
        refresh=true;
    }
}

