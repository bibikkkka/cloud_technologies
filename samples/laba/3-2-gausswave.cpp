#pragma cling add_include_path("../../lib/")

const  int N = 10;
const  int T = 10;
double area[N+2] = {0.0};

#include "3-2-gausswave.hpp"


int main() {
    engine eng;
    basesim_engine teng;
        
    Begin b(eng, teng);
    Stage s[N];
    End   e(eng);
        
    area[0] = 100.0;
        
    border* last_out = &b.out;
    e.in(s[N-1].out);
        
    for(int i=0; i<N; i++){
        s[i].engines(eng);  s[i].offset = i+1; 
        s[i].in(*last_out); last_out = &s[i].out;
    }
    
    eng.start();
    teng.run();
    
    for(int i=0; i<N+2; i++) cout << area[i] << " ";
    cout << endl << endl;
        
    cout << (eng.stopped() ? "Success!!!" : "Failure...") << std::endl;

    std::cout << "Maximum number of tasks executed in parallel : " << teng.Pmax() << std::endl;
    std::cout << "Time of sequential execution of all tasks    : " << teng.T1() << std::endl;
    std::cout << "Time of parallel   execution of all tasks    : " << teng.Tp() << std::endl;
}