/*$TET$$header*/
/*--------------------------------------------------------------------------*/
/*  Copyright 2023 Sergei Vostokin                                          */
/*                                                                          */
/*  Licensed under the Apache License, Version 2.0 (the "License");         */
/*  you may not use this file except in compliance with the License.        */
/*  You may obtain a copy of the License at                                 */
/*                                                                          */
/*  http://www.apache.org/licenses/LICENSE-2.0                              */
/*                                                                          */
/*  Unless required by applicable law or agreed to in writing, software     */
/*  distributed under the License is distributed on an "AS IS" BASIS,       */
/*  WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.*/
/*  See the License for the specific language governing permissions and     */
/*  limitations under the License.                                          */
/*--------------------------------------------------------------------------*/

#pragma once

#include <templet.hpp>
#include <iostream>
#include <everest.hpp>
#include <sstream>

using namespace templet;
using namespace std;

string everest_app_id = "everest-application-ID";
string everest_resource_id = "";
bool local_mode = true;

class border : public templet::message {
public:
	border(templet::actor*a=0, templet::message_adaptor ma=0) :templet::message(a, ma) {}
};
/*$TET$*/

#pragma templet !Begin(out!border)

struct Begin :public templet::actor {
	static void on_out_adapter(templet::actor*a, templet::message*m) {
		((Begin*)a)->on_out(*(border*)m);}

	Begin(templet::engine&e) :Begin() {
		Begin::engines(e);
	}

	Begin() :templet::actor(true),
		out(this, &on_out_adapter)
	{
/*$TET$Begin$Begin*/
        wave_num = 0;
/*$TET$*/
	}

	void engines(templet::engine&e) {
		templet::actor::engine(e);
/*$TET$Begin$engines*/
/*$TET$*/
	}

	void start() {
/*$TET$Begin$start*/
        on_out(out);
/*$TET$*/
	}

	inline void on_out(border&m) {
/*$TET$Begin$out*/
        if(++wave_num <= T) out.send();
/*$TET$*/
	}

	border out;

/*$TET$Begin$$footer*/
    int wave_num;
/*$TET$*/
};

#pragma templet Stage(in?border,out!border,t:everest)

struct Stage :public templet::actor {
	static void on_in_adapter(templet::actor*a, templet::message*m) {
		((Stage*)a)->on_in(*(border*)m);}
	static void on_out_adapter(templet::actor*a, templet::message*m) {
		((Stage*)a)->on_out(*(border*)m);}
	static void on_t_adapter(templet::actor*a, templet::task*t) {
		((Stage*)a)->on_t(*(templet::everest_task*)t);}

	Stage(templet::engine&e,templet::everest_engine&te_everest) :Stage() {
		Stage::engines(e,te_everest);
	}

	Stage() :templet::actor(false),
		out(this, &on_out_adapter),
		t(this, &on_t_adapter)
	{
/*$TET$Stage$Stage*/
        _in = 0; 
        task_submitted = false;
        t.app_id(everest_app_id.c_str());
/*$TET$*/
	}

	void engines(templet::engine&e,templet::everest_engine&te_everest) {
		templet::actor::engine(e);
		t.engine(te_everest);
/*$TET$Stage$engines*/
/*$TET$*/
	}

	inline void on_in(border&m) {
/*$TET$Stage$in*/
        _in = &m;
        calculate();
/*$TET$*/
	}

	inline void on_out(border&m) {
/*$TET$Stage$out*/
        calculate();
/*$TET$*/
	}

	inline void on_t(templet::everest_task&t) {
/*$TET$Stage$t*/
        json& result = t.result();
        area[offset] = result["value"].get<double>();
        task_submitted = false;
        _in->send(); out.send();
/*$TET$*/
	}

	void in(border&m) { m.bind(this, &on_in_adapter); }
	border out;
	templet::everest_task t;

/*$TET$Stage$$footer*/
    void calculate(){
        if(!task_submitted && access(_in) && access(out)){
            if(local_mode){
                area[offset] = 0.5*(area[offset-1]+area[offset+1]);
                _in->send(); out.send();
                return;
            }

            std::ostringstream task_name;
            task_name << "gausswave-stage-offset-" << offset;

            json input;
            input["name"] = task_name.str();
            input["inputs"]["left"] = area[offset-1];
            input["inputs"]["right"] = area[offset+1];
            input["inputs"]["offset"] = offset;
            if(!everest_resource_id.empty()){
                input["resources"][0] = everest_resource_id;
            }
            task_submitted = t.submit(input);
        }        
    }
    border* _in;
    int  offset;
    bool task_submitted;
/*$TET$*/
};

#pragma templet End(in?border)

struct End :public templet::actor {
	static void on_in_adapter(templet::actor*a, templet::message*m) {
		((End*)a)->on_in(*(border*)m);}

	End(templet::engine&e) :End() {
		End::engines(e);
	}

	End() :templet::actor(false)
	{
/*$TET$End$End*/
        wave_num = 0;
/*$TET$*/
	}

	void engines(templet::engine&e) {
		templet::actor::engine(e);
/*$TET$End$engines*/
/*$TET$*/
	}

	inline void on_in(border&m) {
/*$TET$End$in*/
        if(++wave_num == T) stop();
        else m.send();
/*$TET$*/
	}

	void in(border&m) { m.bind(this, &on_in_adapter); }

/*$TET$End$$footer*/
    int wave_num;
/*$TET$*/
};

/*$TET$$footer*/
/*$TET$*/
