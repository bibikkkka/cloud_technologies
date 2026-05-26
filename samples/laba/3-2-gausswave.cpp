#pragma cling add_include_path("../../lib/")

const  int N = 10;
const  int T = 10;
double area[N+2] = {0.0};

#include "3-2-gausswave.hpp"


int main(int argc, char** argv) {
    string access_token = "everest-access-token";

    if(argc >= 3){
        access_token = argv[1];
        everest_app_id = argv[2];
    }
    if(argc >= 4){
        everest_resource_id = argv[3];
    }

    engine eng;
    everest_engine teng(access_token.c_str());

    local_mode = argc < 3 || everest_app_id == "everest-application-ID";

    if(local_mode){
        cout << "Running in local mode. Pass <access-token> <everest-app-id> [everest-resource-id] to use Everest." << endl;
    }

    if(!local_mode && !teng){
        cout << "task engine is not connected to the Everest server..." << endl;
        return EXIT_FAILURE;
    }
        
    Begin b(eng);
    Stage s[N];
    End   e(eng);
        
    area[0] = 100.0;
        
    border* last_out = &b.out;
    e.in(s[N-1].out);
        
    for(int i=0; i<N; i++){
        s[i].engines(eng, teng);  s[i].offset = i+1; 
        s[i].in(*last_out); last_out = &s[i].out;
    }
    
    eng.start();

    if(!local_mode) teng.run();
    
    for(int i=0; i<N+2; i++) cout << area[i] << " ";
    cout << endl << endl;
        
    cout << (eng.stopped() ? "Success!!!" : "Failure...") << std::endl;

    if(!eng.stopped()){
        templet::everest_error err;
        if(!local_mode && teng.error(&err)) templet::everest_engine::print_error(&err);
        else cout << "Logical error" << endl;
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
