//----------Question bank management system-----------------
#include <iostream>
#include <algorithm>
#include <string>
#include <vector>
#include <map>
#include <set>
#include <list>
#include <queue>
#include <stack>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <cctype>
using namespace std;


const int mx_mark = 200;
const int max_u = 10;
const string d_arr[3] = {"Easy", "Medium", "Hard"};

struct Question;
struct section_structure;
struct qblueprint;
struct subject_structure;
struct exam_schedule;
struct gen_paper;
class Blueprint;
class Subject;
class ExamSchedule;
class qEdit;

inline bool is_empty_str(const string &s);
inline double get_pct(int p, int tot);
string clean_str(const string &s);
bool chk_date(const string &d);
bool is_pos_num(const string &s);
void openOut(ofstream &out, const string &fn);
void openIn(ifstream &in, const string &fn);

//------------------------------------------------------------- function overloading
void showHead(const string &t);
void showHead(const string &t, int n);

//--------------------------------------------------- recursion functions

int sum_marks_rec(const vector<Question> &v, int idx);
bool pick_exact_rec(const vector<Question> &pool, int idx, int need, vector<Question> &res);




// -------------------------------------------------------- filters for function pointers
bool by_id(const Question &x, const Question &y);
bool by_marks(const Question &x, const Question &y);
bool by_unit(const Question &x, const Question &y);
bool by_diff(const Question &x, const Question &y);

bool f_diff(const Question &q, const string &v);
bool f_unit(const Question &q, const string &v);
bool f_sub(const Question &q, const string &v);
bool f_type(const Question &q, const string &v);
bool f_stat(const Question &q, const string &v);

//================================================ friend function {for exception report}===============================================
void excepReport(const qEdit &qb, const vector<gen_paper> &paps, const vector<exam_schedule> &schs);

//============================================= template function (search by id)
template <typename T>
int getIdx(const vector<T> &arr, const string &key, string (*fn)(const T&)){
    for(size_t i=0;i<arr.size();i++){
        if(fn(arr[i]) == key) return (int)i;
    }
    return -1;
}

// template class + specialization for checking input
template <typename T>
class valBox{
    T lo, hi;
    public:
    valBox(T a, T b) : lo(a), hi(b) {}
    bool ok(const T &x) const {
        return x >= lo && x <= hi;
    }
};

template <>
class valBox<string>{
    size_t min_l;
    public:
    valBox(size_t l = 1) : min_l(l) {}
    bool ok(const string &s) const {
        return !is_empty_str(s) && clean_str(s).size() >= min_l;
    }
};

// base class for polymorphism
class MgmtBase{
    public:
    virtual void showInfo() const = 0;
    virtual ~MgmtBase() {}
};


//-------------------Question record structure---------------------------------
struct Question{
    string qid;
    int sub_code = 0;
    string qtext;
    string qtype;
    int qmark = 0;
    string qDiff;
    int qunit = 0;
    string qOut;
    string qRef;
    bool active = true;
    int used_cnt = 0;

    bool operator==(const Question &o) const {
        return qid == o.qid;
    }

    bool operator<(const Question &o) const {
        return qmark < o.qmark;
    }

    friend ostream& operator<<(ostream &os, const Question &q){
        os << "[" << q.qid << "] Sub:" << q.sub_code << " | " << q.qtext
           << " (" << q.qtype << ", " << q.qmark << "m, " << q.qDiff
           << ", Unit " << q.qunit << ", " << q.qOut
           << ", " << (q.active ? "Active" : "Inactive") << ", Used:" << q.used_cnt << ")";
        return os;
    }
};


//--------------------Structure for Section--------------------------------------
struct section_structure{
    int sec_id = 0, sec_mark = 0, q_cnt = 0;
    string sec_name;
};



//---------------------Blueprint Structure---------------------------------------
struct qblueprint{
    string bp_id;
    int sub_code = 0;
    int tot_mark = 0, dur = 0;
    string u_cov;
    string diff;
    vector<section_structure> sec;

    bool operator==(const qblueprint &o) const {
        return bp_id == o.bp_id;
    }
};



//-------------------Structure of Subject---------------------------------------d
struct subject_structure{
    int sub_code = 0, sem = 0;
    string sub_title, s_co, s_unit;

    bool operator==(const subject_structure &o) const {
        return sub_code == o.sub_code;
    }
};



//-------------------Structure of Exam Schedule---------------------------------
struct exam_schedule{
    string exam_id;
    int sub_code = 0;
    string paper_ref;
    string exam_date;
    string exam_time;
    string venue;
    string status = "Scheduled";

    bool operator==(const exam_schedule &o) const {
        return exam_id == o.exam_id;
    }
};

//-------------------Structure for Generated Paper-------------------------------
struct gen_paper{
    string p_ver;
    string bp_id;
    int sub_code = 0;
    int tot_m = 0;
    int cur_m = 0;
    int dur = 0;
    string status = "Draft";
    vector<Question> q_arr;

    bool operator==(const gen_paper &o) const {
        return p_ver == o.p_ver;
    }
};


//-----------------helper functions-----------------
inline bool is_empty_str(const string &s){
    for(size_t i=0;i<s.size();i++){
        if(!isspace((unsigned char)s[i])) return false;
    }
    return true;
}

inline double get_pct(int p, int tot){
    if(tot <= 0) return 0.0;
    return (static_cast<double>(p) * 100.0) / tot;
}

string clean_str(const string &s){
    size_t st = 0;
    while(st < s.size() && isspace((unsigned char)s[st])) st++;
    size_t en = s.size();
    while(en > st && isspace((unsigned char)s[en - 1])) en--;
    return s.substr(st, en - st);
}

bool chk_date(const string &d){
    // =================> date format to display in quesp YYYY-MM-DD-----------------------------------
    if(d.size() != 10 || d[4] != '-' || d[7] != '-') return false;
    for(int i=0;i<10;i++){
        if(i==4 || i==7) continue;
        if(!isdigit((unsigned char)d[i])) return false;
    }
    int yr = stoi(d.substr(0,4));
    int mo = stoi(d.substr(5,2));
    int dy = stoi(d.substr(8,2));
    if(yr < 2000 || yr > 2100 || mo < 1 || mo > 12 || dy < 1 || dy > 31) return false;
    return true;
}

bool is_pos_num(const string &s){
    string t = clean_str(s);
    if(t.empty()) return false;
    for(size_t i=0;i<t.size();i++){
        if(!isdigit((unsigned char)t[i])) return false;
    }
    return stoi(t) > 0;
}



void openOut(ofstream &out, const string &fn){
    out.open(fn);
    if(!out.is_open()){
        throw runtime_error("Cant open file for writing: " + fn);
    }
}

void openIn(ifstream &in, const string &fn){
    in.open(fn);
    if(!in.is_open()){
        throw runtime_error("File not found or cant open: " + fn);
    }
}

bool take_int(int &x){
    if(!(cin >> x)){
        cin.clear();
        cin.ignore(1000, '\n');
        return false;
    }
    return true;
}

void getNum(int &x, const string &nm, int lo = 1, int hi = 100000){
    if(!take_int(x)){
        throw invalid_argument("Invalid number for " + nm + "!");
    }
    valBox<int> vb(lo, hi);
    if(!vb.ok(x)){
        throw out_of_range(nm + " must be between " + to_string(lo) + " and " + to_string(hi) + "!");
    }
}

void getLine(string &out, const string &nm){
    getline(cin, out);
    out = clean_str(out);
    valBox<string> sb(1);
    if(!sb.ok(out)){
        throw invalid_argument(nm + " cannot be blank!");
    }
    if(out.find('|') != string::npos){
        throw invalid_argument(nm + " cannot have '|' symbol!");
    }
}

void getWord(string &out, const string &nm){
    cin >> out;
    out = clean_str(out);
    valBox<string> sb(1);
    if(!sb.ok(out)){
        throw invalid_argument(nm + " cannot be blank!");
    }
    if(out.find('|') != string::npos){
        throw invalid_argument(nm + " cannot have '|' symbol!");
    }
}

void showHead(const string &t){
    cout << "\n================ " << t << " ================\n";
}

void showHead(const string &t, int n){
    cout << "\n================ " << t << " (" << n << ") ================\n";
}

// recursive total marks
int sum_marks_rec(const vector<Question> &v, int idx){
    if(idx >= (int)v.size()) return 0;
    return v[idx].qmark + sum_marks_rec(v, idx + 1);
}

// recursive subset match for exact marks
bool pick_exact_rec(const vector<Question> &pool, int idx, int need, vector<Question> &res){
    if(need == 0) return true;
    if(idx >= (int)pool.size() || need < 0) return false;
    if(pool[idx].qmark <= need){
        res.push_back(pool[idx]);
        if(pick_exact_rec(pool, idx + 1, need - pool[idx].qmark, res)) return true;
        res.pop_back();
    }
    return pick_exact_rec(pool, idx + 1, need, res);
}

bool by_id(const Question &x, const Question &y){ 
    return x.qid < y.qid; 
}
bool by_marks(const Question &x, const Question &y){ 
    return x.qmark > y.qmark; 
}
bool by_unit(const Question &x, const Question &y){ 
    return x.qunit < y.qunit; 
}
bool by_diff(const Question &x, const Question &y){ 
    return x.qDiff < y.qDiff; 
}

bool f_diff(const Question &q, const string &v){ 
    return q.qDiff == v; 
}
bool f_unit(const Question &q, const string &v){ 
    return is_pos_num(v) && q.qunit == stoi(v); 
}
bool f_sub(const Question &q, const string &v){ 
    return is_pos_num(v) && q.sub_code == stoi(v); 
}
bool f_type(const Question &q, const string &v){ 
    return q.qtype == v; 
}
bool f_stat(const Question &q, const string &v){
    if(v == "Active" || v == "active" || v == "1") return q.active;
    if(v == "Inactive" || v == "inactive" || v == "0") return !q.active;
    return false;
}

string bp_key(const qblueprint &b){ 
    return b.bp_id; 
}
string ex_key(const exam_schedule &e){ 
    return e.exam_id; 
}
string pap_key(const gen_paper &p){ 
    return p.p_ver; 
}


//-------------------------------Subject Class------------------------------------------------
class Subject : public MgmtBase{
    vector<subject_structure> sub;
    static int sub_ops;
    public:
        Subject() {}
        Subject(const Subject &o) : sub(o.sub) {}
        ~Subject() {}

        static int getSubOps(){ return sub_ops; }

        bool hasSub(int code) const {
            for(const auto &s : sub){
                if(s.sub_code == code) return true;
            }
            return false;
        }

        const subject_structure* getSubPtr(int code) const {
            for(size_t i=0;i<sub.size();i++){
                if(sub[i].sub_code == code) return &sub[i];
            }
            return nullptr;
        }

        bool chkSubUnit(int code, int u) const {
            const subject_structure *p = getSubPtr(code);
            if(!p) return false;
            if(is_pos_num(p->s_unit)) return u >= 1 && u <= stoi(p->s_unit);
            return u >= 1 && u <= max_u;
        }

        bool chkSubOut(int code, const string &co) const {
            const subject_structure *p = getSubPtr(code);
            if(!p || is_empty_str(co)) return false;
            stringstream ss(p->s_co);
            string tok;
            while(getline(ss, tok, ',')){
                if(clean_str(tok) == clean_str(co)) return true;
            }
            return p->s_co.find(clean_str(co)) != string::npos;
        }

        void saveTxt() const {
            ofstream subfile;
            openOut(subfile, "Subject.txt");
            for(const auto &s : sub){
                subfile<<s.sub_code<<"|"<<s.sub_title<<"|"<<s.sem<<"|"<<s.s_unit<<"|"<<s.s_co<<endl;
            }
            subfile.close();
        }

        void loadTxt(const string &fn = "Subject.txt"){
            ifstream subfile;
            try{
                openIn(subfile, fn);
            }catch(const runtime_error &){
                throw; // rethrow to caller
            }
            sub.clear();
            string ln;
            while(getline(subfile, ln)){
                if(is_empty_str(ln)) continue;
                stringstream ss(ln);
                subject_structure s;
                string c1, c2;
                getline(ss, c1, '|');
                getline(ss, s.sub_title, '|');
                getline(ss, c2, '|');
                getline(ss, s.s_unit, '|');
                getline(ss, s.s_co);
                if(!c1.empty() && !c2.empty()){
                    s.sub_code = stoi(c1);
                    s.sem = stoi(c2);
                    sub.push_back(s);
                }
            }
            subfile.close();
        }



        void showInfo() const override {
            if(sub.empty()){
                cout<<"\nNo subjects found!\n";
                return;
            }
            showHead("SUBJECTS LIST", (int)sub.size());
            for(size_t i=0;i<sub.size();i++){
                cout<<(i+1)<<". Code: "<<sub[i].sub_code<<" | Title: "<<sub[i].sub_title
                    <<" | Sem: "<<sub[i].sem<<" | Units: "<<sub[i].s_unit
                    <<" | COs: "<<sub[i].s_co<<endl;
            }
        }

        void addSubject(){
            try{
                subject_structure s;
                cout<<"Enter Subject Code [whole number, e.g. 101]: ";
                getNum(s.sub_code, "Subject Code", 1, 999999);
                if(hasSub(s.sub_code)){
                    throw invalid_argument("Duplicate Subject Code! Already exists.");
                }
                cout<<"Enter Subject Title [text, e.g. Object Oriented Programming]: ";
                cin.ignore(1000,'\n');
                getLine(s.sub_title, "Subject Title");
                cout<<"Enter Semester [number 1-12, e.g. 2]: ";
                getNum(s.sem, "Semester", 1, 12);
                cout<<"Enter Number of Units [number 1-10, e.g. 5]: ";
                cin.ignore(1000,'\n');
                getLine(s.s_unit, "Number of Units");
                if(is_pos_num(s.s_unit) && stoi(s.s_unit) > max_u){
                    throw out_of_range("Units cannot be more than " + to_string(max_u) + "!");
                }
                cout<<"Enter Course Outcomes [comma-separated, e.g. CO1,CO2,CO3]: ";
                getLine(s.s_co, "Course Outcomes");
                this->sub.push_back(s);
                sub_ops++;
                saveTxt();
                cout<<"Subject added Successfully!\n";
            }catch(const exception &e){
                cout<<"\nError: "<<e.what()<<endl;
            }
        }

        vector<subject_structure> getSubs() const {
            return sub;
        }
};
int Subject::sub_ops = 0;


class Blueprint : public MgmtBase{
    vector<qblueprint> bluep; //-----blueprint as a rec
    vector<section_structure> sec_struct; // -----section structure as a rec => to be stored in blueprint
    qblueprint b;

    public:
        Blueprint() {}
        ~Blueprint() {}

        bool hasBp(const string &id) const {
            return getIdx(bluep, id, bp_key) != -1;
        }

        void saveTxt() const {
            ofstream bluepfile;
            openOut(bluepfile, "Blueprint.txt");
            for(const auto &bp : bluep){
                bluepfile<<"BP|"<<bp.bp_id<<"|"<<bp.sub_code<<"|"<<bp.tot_mark<<"|"
                         <<bp.dur<<"|"<<bp.u_cov<<"|"<<bp.diff<<"|"<<bp.sec.size()<<endl;
                for(const auto &s : bp.sec){
                    bluepfile<<"SEC|"<<s.sec_id<<"|"<<s.sec_name<<"|"<<s.sec_mark<<"|"<<s.q_cnt<<endl;
                }
            }
            bluepfile.close();
        }

        void loadTxt(const string &fn = "Blueprint.txt"){
            ifstream bluepfile;
            try{
                openIn(bluepfile, fn);
            }catch(const runtime_error &){
                throw;
            }
            bluep.clear();
            string ln;
            while(getline(bluepfile, ln)){
                if(is_empty_str(ln)) continue;
                stringstream ss(ln);
                string tag;
                getline(ss, tag, '|');
                if(tag == "BP"){
                    qblueprint bp;
                    string a1, a2, a3, a4;
                    getline(ss, bp.bp_id, '|');
                    getline(ss, a1, '|');
                    getline(ss, a2, '|');
                    getline(ss, a3, '|');
                    getline(ss, bp.u_cov, '|');
                    getline(ss, bp.diff, '|');
                    getline(ss, a4);
                    bp.sub_code = stoi(a1);
                    bp.tot_mark = stoi(a2);
                    bp.dur = stoi(a3);
                    int sc = stoi(a4);
                    for(int i=0;i<sc;i++){
                        if(!getline(bluepfile, ln)) break;
                        stringstream ss2(ln);
                        string st, x1, x2, x3;
                        section_structure s;
                        getline(ss2, st, '|');
                        getline(ss2, x1, '|');
                        getline(ss2, s.sec_name, '|');
                        getline(ss2, x2, '|');
                        getline(ss2, x3);
                        s.sec_id = stoi(x1);
                        s.sec_mark = stoi(x2);
                        s.q_cnt = x3.empty() ? 0 : stoi(x3);
                        bp.sec.push_back(s);
                    }
                    bluep.push_back(bp);
                }
            }
            bluepfile.close();
        }



    //-----------------create blueprint-----------------
        void createBlueprint(const Subject &sObj){
            try{
                b = qblueprint();
                b.sec.clear();
                cout<<"Enter Blueprint ID [one word, e.g. BP01]: ";
                getWord(b.bp_id, "Blueprint ID");
                if(hasBp(b.bp_id)){
                    throw invalid_argument("Duplicate Blueprint ID!");
                }
                cout<<"Enter Subject Code [whole number matching an existing subject, e.g. 101]: ";
                getNum(b.sub_code, "Subject Code", 1, 999999);
                if(!sObj.hasSub(b.sub_code)){
                    throw runtime_error("Subject Code not found! Add subject first.");
                }
                cout<<"Enter Total Marks [whole number 1-200, e.g. 100]: ";
                getNum(b.tot_mark, "Total Marks", 1, mx_mark);
                cout<<"Enter Duration in Minutes [whole number 1-600, e.g. 180]: ";
                getNum(b.dur, "Duration", 1, 600);
                cout<<"Enter Unit Coverage [text, e.g. Unit 1, Unit 2, Unit 3]: ";
                cin.ignore(1000,'\n');
                getLine(b.u_cov, "Unit Coverage");
                cout<<"Section Structure\n";
                cout<<"Enter Number of Sections [whole number 1-20, e.g. 3]: ";
                int n;
                getNum(n, "Number of sections", 1, 20);
                int sec_sum = 0;
                for(int i=0;i<n;i++){
                    section_structure s = createSection(); // =>dont forget to add clear
                    sec_sum += s.sec_mark;
                    b.sec.push_back(s);
                }
                if(sec_sum != b.tot_mark){
                    throw invalid_argument("Section marks sum (" + to_string(sec_sum) + ") does not match Total Marks (" + to_string(b.tot_mark) + ")!");
                }
                cout<<"Enter Difficulty Level [Easy, Medium, or Hard]: ";
                cin.ignore(1000,'\n');
                getLine(b.diff, "Difficulty Level");
                bluep.push_back(b);
                saveTxt();
                cout<<"Blueprint details added Successfully!"<<endl;
            }catch(const exception &e){
                cout<<"\nError: "<<e.what()<<endl;
            }
        }

        //------------------create section structure-----------------
        section_structure createSection(){
            section_structure s;
            cout<<"Enter Section ID [whole number 1-100, e.g. 1]: ";
            getNum(s.sec_id, "Section ID", 1, 100);
            cout<<"Enter Section Name [text, e.g. Part A]: ";
            cin.ignore(1000,'\n');
            getLine(s.sec_name, "Section Name");
            cout<<"Enter Section Marks [whole number, e.g. 20]: ";
            getNum(s.sec_mark, "Section Marks", 1, mx_mark);
            cout<<"Enter Question Count [whole number, e.g. 5]: ";
            getNum(s.q_cnt, "Question Count", 1, 100);
            cout<<"Section details added Successfully!"<<endl;
            return s;
        }
        //------------------display blueprint-----------------
        void displayBlueprint() const {
            if(bluep.empty()){
                cout<<"\nNo blueprints found!\n";
                return;
            }
            for(size_t i=0;i<bluep.size();i++){
                const auto &bp = bluep[i];
                cout<<string(20,'-')<<endl;
                cout<<string(10,' ')<<"Blueprint ID: "<<bp.bp_id<<" | Subject: "<<bp.sub_code<<endl;
                cout<<string(18,' ')<<"Total Marks: "<<bp.tot_mark<<endl;
                cout<<string(18,' ')<<"Total Duration: "<<bp.dur<<endl;
                cout<<string(10,' ')<<"Unit Coverage: "<<bp.u_cov<<endl;
                cout<<string(10,' ')<<"Difficulty Level: "<<bp.diff<<endl;
                for(const auto &s : bp.sec){
                    cout<<string(10,' ')<<"Section ["<<s.sec_id<<"] "<<s.sec_name<<" ("<<s.sec_mark<<" marks, "<<s.q_cnt<<" qs)\n";
                }
                cout<<string(2,'\n');
            }
        }

        void showInfo() const override {
            displayBlueprint();
        }

        vector<qblueprint> getBlueprints() const {
            return bluep;
        }
            
};


//-------------------------------Exam Schedule Class------------------------------------------
class ExamSchedule : public MgmtBase{
    vector<exam_schedule> schedules;
    public:
        ExamSchedule() {}
        ~ExamSchedule() {}

        bool hasExam(const string &id) const {
            return getIdx(schedules, id, ex_key) != -1;
        }

        void saveTxt() const {
            ofstream examsche;
            openOut(examsche, "ExamSchedule.txt");
            for(const auto &es : schedules){
                examsche<<es.exam_id<<"|"<<es.sub_code<<"|"<<es.paper_ref<<"|"<<es.exam_date<<"|"<<es.exam_time<<"|"<<es.venue<<"|"<<es.status<<endl;
            }
            examsche.close();
        }

        void loadTxt(const string &fn = "ExamSchedule.txt"){
            ifstream examsche;
            try{
                openIn(examsche, fn);
            }catch(const runtime_error &){
                throw;
            }
            schedules.clear();
            string ln;
            while(getline(examsche, ln)){
                if(is_empty_str(ln)) continue;
                stringstream ss(ln);
                exam_schedule es;
                string c1;
                getline(ss, es.exam_id, '|');
                getline(ss, c1, '|');
                getline(ss, es.paper_ref, '|');
                getline(ss, es.exam_date, '|');
                getline(ss, es.exam_time, '|');
                getline(ss, es.venue, '|');
                getline(ss, es.status);
                es.exam_id = clean_str(es.exam_id);
                es.sub_code = stoi(clean_str(c1));
                es.paper_ref = clean_str(es.paper_ref);
                es.exam_date = clean_str(es.exam_date);
                es.exam_time = clean_str(es.exam_time);
                es.venue = clean_str(es.venue);
                es.status = is_empty_str(es.status) ? "Scheduled" : clean_str(es.status);
                schedules.push_back(es);
            }
            examsche.close();
        }



        //-----------------add exam schedule-----------------
        void addSchedule(const Subject &sObj, const vector<gen_paper> &paps){
            try{
                exam_schedule es;
                cout<<"Enter Exam ID [one word, e.g. EXAM01]: ";
                getWord(es.exam_id, "Exam ID");
                if(hasExam(es.exam_id)){
                    throw invalid_argument("Duplicate Exam ID! Already exists.");
                }
                cout<<"Enter Subject Code [whole number matching an existing subject, e.g. 101]: ";
                getNum(es.sub_code, "Subject Code", 1, 999999);
                if(!sObj.hasSub(es.sub_code)){
                    throw runtime_error("Subject Code not found! Add subject first.");
                }
                cout<<"Enter Paper Reference [must match a finalized paper, e.g. QP_V1]: ";
                cin.ignore(1000,'\n');
                getLine(es.paper_ref, "Paper Reference");
                int p_idx = getIdx(paps, es.paper_ref, pap_key);
                if(p_idx == -1){
                    throw runtime_error("Paper Reference not found! Generate paper first.");
                }
                if(paps[p_idx].status != "Finalized"){
                    throw invalid_argument("Draft paper cannot be scheduled! Finalize it first.");
                }
                cout<<"Enter Exam Date [YYYY-MM-DD, e.g. 2026-12-20]: ";
                getLine(es.exam_date, "Exam Date");
                if(!chk_date(es.exam_date)){
                    throw invalid_argument("Wrong date format! Use YYYY-MM-DD.");
                }
                cout<<"Enter Exam Time [text, e.g. 10:00 AM - 1:00 PM]: ";
                getLine(es.exam_time, "Exam Time");
                cout<<"Enter Venue [text, e.g. Hall A]: ";
                getLine(es.venue, "Venue");

                es.status = "Scheduled";
                schedules.push_back(es);
                saveTxt();
                cout<<"\nExam schedule added Successfully!\n";
            }catch(const exception &e){
                cout<<"\nError: "<<e.what()<<endl;
            }
        }

        //-----------------update or cancel schedule-----------------
        void changeSchedStatus(){
            if(schedules.empty()){
                cout<<"\nNo exam schedules found!\n";
                return;
            }
            try{
                string id;
                cout<<"Enter Exam ID to update [one word, e.g. EXAM01]: ";
                getWord(id, "Exam ID");
                int idx = getIdx(schedules, id, ex_key);
                if(idx == -1){
                    cout<<"\nExam schedule not found!\n";
                    return;
                }
                cout<<"Current Status: "<<schedules[idx].status<<endl;
                cout<<"1. Mark Completed\n2. Cancel Schedule\nEnter Choice [1 or 2]: ";
                int ch;
                getNum(ch, "Choice", 1, 2);
                if(schedules[idx].status == "Cancelled"){
                    throw invalid_argument("Not allowed: Exam schedule is already Cancelled!");
                }
                if(schedules[idx].status == "Completed"){
                    throw invalid_argument("Not allowed: Completed schedule cannot be changed!");
                }
                schedules[idx].status = (ch == 1) ? "Completed" : "Cancelled";
                saveTxt();
                cout<<"\nSchedule updated to "<<schedules[idx].status<<"!\n";
            }catch(const exception &e){
                cout<<"\nError: "<<e.what()<<endl;
            }
        }

        //-----------------display exam schedules-----------------
        void displaySchedules() const {
            if(schedules.empty()){
                cout<<"\nNo exam schedules found!\n";
                return;
            }
            for(size_t i=0;i<schedules.size();i++){
                const auto &es = schedules[i];
                cout<<string(25,'-')<<endl;
                cout<<"Schedule #"<<(i+1)<<endl;
                cout<<"Exam ID: "<<es.exam_id<<endl;
                cout<<"Subject Code: "<<es.sub_code<<endl;
                cout<<"Paper Reference: "<<es.paper_ref<<endl;
                cout<<"Exam Date: "<<es.exam_date<<endl;
                cout<<"Exam Time: "<<es.exam_time<<endl;
                cout<<"Venue: "<<es.venue<<endl;
                cout<<"Status: "<<es.status<<endl;
                cout<<string(25,'-')<<endl;
            }
        }

        void showInfo() const override {
            displaySchedules();
        }

        //-----------------exam timetable report------------------------------------------------------------
        void timetableReport() const {
            if(schedules.empty()){
                cout<<"\nNo exam schedules found to generate report!\n";
                return;
            }

            vector<exam_schedule> tempSched = schedules;
            sort(tempSched.begin(), tempSched.end(), [](const exam_schedule &x, const exam_schedule &y){
                if(x.exam_date != y.exam_date) return x.exam_date < y.exam_date;
                return x.exam_id < y.exam_id;
            });

            cout<<"\n================ EXAM TIMETABLE REPORT ================\n";
            for(size_t i = 0; i < tempSched.size(); i++){
                const auto &es = tempSched[i];
                cout<<(i + 1)<<". Exam ID: "<<es.exam_id<<" | Subject: "<<es.sub_code<<" | Date: "<<es.exam_date<<" | Time: "<<es.exam_time<<" | Venue: "<<es.venue<<" | Paper: "<<es.paper_ref<<" | Status: "<<es.status<<endl;
            }
            cout<<"Total Scheduled Exams: "<<tempSched.size()<<endl;
            cout<<"=======================================================\n";
        }

        vector<exam_schedule> getScheds() const {
            return schedules;
        }
};


//---------------Master Question bank class------------------------------------------------------------------
class Question_bank : public MgmtBase{
    protected:
    vector<string> Id;
    public:
    virtual void Add(const Subject &sObj) = 0;
    virtual void Search() = 0;
    virtual ~Question_bank() {}
};


//-----------------Question editing class--------------------------------------------------------------------

class qEdit : public Question_bank{
    Question a;
    vector<Question> Qrec;
    queue<string> rev_q;
    list<string> logs;
    static int q_added_cnt;
    public:
    qEdit() {}
    ~qEdit() {}

    static int getAddedCnt(){ return q_added_cnt; }

    friend void excepReport(const qEdit &qb, const vector<gen_paper> &paps, const vector<exam_schedule> &schs);

    void saveTxt() const {
        ofstream Qp;
        openOut(Qp, "Question_bank.txt");
        for(const auto &ques : Qrec){ //------------------------------For adding all other records into the file(opened in write mode)-----------------------------
            Qp<<ques.qid<<"|"<<ques.sub_code<<"|"<<ques.qtext<<"|"<<ques.qtype<<"|"<<ques.qmark<<"|"<<ques.qDiff<<"|"<<ques.qunit<<"|"<<ques.qOut<<"|"<<ques.qRef<<"|"<<ques.active<<"|"<<ques.used_cnt<<endl;
        }
        Qp.close();
    }

    void loadTxt(){
        ifstream Qp;
        try{
            openIn(Qp, "Question_bank.txt");
        }catch(const runtime_error &){
            throw; // rethrow if missing
        }
        Qrec.clear();
        Id.clear();
        string ln;
        while(getline(Qp, ln)){
            if(is_empty_str(ln)) continue;
            vector<string> cols;
            stringstream ss(ln);
            string p;
            while(getline(ss, p, '|')) cols.push_back(p);
            Question q;
            if(cols.size() >= 12){
                q.qid = cols[0];
                q.sub_code = stoi(cols[1]);
                q.qtext = cols[2];
                q.qtype = cols[3];
                q.qmark = stoi(cols[4]);
                q.qDiff = cols[5];
                q.qunit = stoi(cols[6]);
                q.qOut = cols[7];
                q.qRef = cols[9];
                q.active = (cols[10] == "1");
                q.used_cnt = stoi(cols[11]);
            }else if(cols.size() >= 11){
                q.qid = cols[0];
                q.sub_code = stoi(cols[1]);
                q.qtext = cols[2];
                q.qtype = cols[3];
                q.qmark = stoi(cols[4]);
                q.qDiff = cols[5];
                q.qunit = stoi(cols[6]);
                q.qOut = cols[7];
                q.qRef = cols[8];
                q.active = (cols[9] == "1");
                q.used_cnt = stoi(cols[10]);
            }else if(cols.size() >= 9){
                q.qid = cols[0];
                q.qtext = cols[1];
                q.qtype = cols[2];
                q.qmark = stoi(cols[3]);
                q.qDiff = cols[4];
                q.qunit = stoi(cols[5]);
                q.qOut = cols[6];
                q.qRef = cols[7];
                q.active = (cols[8] == "1");
            }else{
                continue;
            }
            Qrec.push_back(q);
            Id.push_back(q.qid);
        }
        Qp.close();
    }



    void Add(const Subject &sObj) override {
        try{
            a = Question();
            cout<<"Enter Question ID [one word, e.g. Q101]: ";
            getWord(a.qid, "Question ID");
            if((find(Id.begin(),Id.end(),a.qid))!=Id.end()){
                throw invalid_argument("Duplicate Question ID!");
            }
            cout<<"Enter Subject Code [whole number matching an existing subject, e.g. 101]: ";
            getNum(a.sub_code, "Subject Code", 1, 999999);
            if(!sObj.hasSub(a.sub_code)){
                throw runtime_error("Subject Code not found! Add subject first.");
            }
            cout<<"Enter Question Text [full question; spaces allowed, e.g. Explain inheritance in C++]: ";
            cin.ignore(1000,'\n');
            getLine(a.qtext, "Question Text");
            cout<<"Enter Question Type [e.g. MCQ, Short Answer, Long Answer]: ";
            getLine(a.qtype, "Question Type");
            cout<<"Enter Mark [whole number 1-100, e.g. 10]: ";
            getNum(a.qmark, "Mark", 1, 100);
            cout<<"Enter Difficulty [Easy, Medium, or Hard]: ";
            cin.ignore(1000,'\n');
            getLine(a.qDiff, "Difficulty Level");
            cout<<"Enter Question Unit [whole number within subject units, e.g. 2]: ";
            getNum(a.qunit, "Question Unit", 1, max_u);
            if(!sObj.chkSubUnit(a.sub_code, a.qunit)){
                throw out_of_range("Unit exceeds units in Subject!");
            }
            cout<<"Enter Course Outcome [must match subject outcomes, e.g. CO1]: ";
            cin.ignore(1000,'\n');
            getLine(a.qOut, "Outcome");
            if(!sObj.chkSubOut(a.sub_code, a.qOut)){
                throw invalid_argument("Outcome not found in this Subject!");
            }
            cout<<"Enter Reference Answer [text; spaces allowed, e.g. A derived class inherits from a base class]: ";
            getLine(a.qRef, "Reference Answer");
            a.active = true;
            a.used_cnt = 0;

            Id.push_back(a.qid);
            Qrec.push_back(a);
            rev_q.push(a.qid);
            logs.push_back("Added " + a.qid);
            q_added_cnt++;
            saveTxt();
            cout<<"\nQuestion Added Successfully!";
        }catch(const exception &e){
            cout<<"\nError: "<<e.what()<<endl;
        }
    }

    void Edit(const Subject &sObj){
        try{
            cout<<"Enter Question ID to edit [one word, e.g. Q101]: ";
            string id;
            getWord(id, "Question ID");
            for(auto &q : Qrec){
                if(q.qid == id){
                    if(!q.active){
                        throw invalid_argument("Inactive question cannot be edited!");
                    }
                    cout<<"Enter New Question Text [full question; spaces allowed, e.g. Explain inheritance in C++]: ";
                    cin.ignore(1000,'\n');
                    getLine(q.qtext, "Question Text");
                    cout<<"Enter New Question Type [e.g. MCQ, Short Answer, Long Answer]: ";
                    getLine(q.qtype, "Question Type");
                    cout<<"Enter New Mark [whole number 1-100, e.g. 10]: ";
                    getNum(q.qmark, "Mark", 1, 100);
                    cout<<"Enter New Difficulty [Easy, Medium, or Hard]: ";
                    cin.ignore(1000,'\n');
                    getLine(q.qDiff, "Difficulty Level");
                    cout<<"Enter New Question Unit [whole number within subject units, e.g. 2]: ";
                    getNum(q.qunit, "Question Unit", 1, max_u);
                    if(q.sub_code > 0 && !sObj.chkSubUnit(q.sub_code, q.qunit)){
                        throw out_of_range("Unit exceeds units in Subject!");
                    }
                    cout<<"Enter New Course Outcome [e.g. CO1]: ";
                    cin.ignore(1000,'\n');
                    getLine(q.qOut, "Outcome");
                    cout<<"Enter New Reference Answer [text; spaces allowed]: ";
                    getLine(q.qRef, "Reference Answer");

                    logs.push_back("Edited " + q.qid);
                    saveTxt();
                    cout<<"\nQuestion edited successfully!";
                    return;
                }
            }
            cout<<"\nQuestion not found!";
        }catch(const exception &e){
            cout<<"\nError: "<<e.what()<<endl;
        }
    }

    //----------------Search question by Id---------------
    void Search() override {
        string id ;
        cout<<"Enter Question ID to search [one word, e.g. Q101]: ";
        cin>>id;
        for(vector<Question>::const_iterator it = Qrec.begin(); it != Qrec.end(); ++it){
            if(it->qid == id){
                cout<<"\nQuestion found!";
                cout<<"\nQuestion ID: "<<it->qid<<endl;
                cout<<"Subject Code: "<<it->sub_code<<endl;
                cout<<"Question Text: "<<it->qtext<<endl;
                cout<<"Question Type: "<<it->qtype<<endl;
                cout<<"Mark: "<<it->qmark<<endl;
                cout<<"Question Difficulty: "<<it->qDiff<<endl;
                cout<<"Question Unit: "<<it->qunit<<endl;
                cout<<"Outcome: "<<it->qOut<<endl;
                cout<<"Reference Answer: "<<it->qRef<<endl;
                cout<<"Status: "<<(it->active ? "Active" : "Inactive")<<endl;
                cout<<"Used Count: "<<it->used_cnt<<endl;
                return;
            }
        }
        cout<<"\nQuestion not found!";
    }

    //-----------------deactivate question-----------------
    void Deactivate(){
        string id;
        cout<<"Enter Question ID to deactivate [one word, e.g. Q101]: ";
        cin>>id;
        for(auto &q : Qrec){
            if(q.qid == id){
                if(!q.active){
                    cout<<"\nQuestion is already deactivated!";
                    return;
                }
                q.active = false;
                logs.push_back("Deactivated " + q.qid);
                saveTxt();
                cout<<"\nQuestion deactivated successfully!";
                return;
            }
        }
        cout<<"\nQuestion not found!";
    }


    //-----------------filter questions using function pointers-----------------
    void Filter(){
        if(Qrec.empty()){
            cout<<"\nQuestion bank is empty! No records to filter.\n";
            return;
        }
        cout<<"\nFilter by:\n1. Difficulty\n2. Unit\n3. Subject Code\n4. Type\n5. Status (Active/Inactive)\nEnter Filter Choice [1-5]: ";
        int ch;
        if(!take_int(ch) || ch < 1 || ch > 5){
            cout<<"\nInvalid filter option!\n";
            return;
        }
        bool (*fp)(const Question&, const string&) = f_diff;
        string val;
        cin.ignore(1000,'\n');
        if(ch == 1){ cout<<"Enter Difficulty [Easy, Medium, or Hard]: "; fp = f_diff; }
        else if(ch == 2){ cout<<"Enter Unit Number [whole number, e.g. 2]: "; fp = f_unit; }
        else if(ch == 3){ cout<<"Enter Subject Code [whole number, e.g. 101]: "; fp = f_sub; }
        else if(ch == 4){ cout<<"Enter Question Type [e.g. MCQ, Short Answer, Long Answer]: "; fp = f_type; }
        else{ cout<<"Enter Status [Active or Inactive]: "; fp = f_stat; }

        getline(cin, val);
        val = clean_str(val);

        int mCnt = 0;
        cout<<"\nMatching Questions:\n";
        for(const auto &q : Qrec){
            if(fp(q, val)){
                cout<<q<<endl;
                mCnt++;
            }
        }
        if(mCnt == 0){
            cout<<"No matching questions found for '"<<val<<"'!\n";
        }
    }

    //-----------------sort questions using function pointers-----------------
    void SortQ(){
        if(Qrec.empty()){
            cout<<"\nNo questions to sort!\n";
            return;
        }
        cout<<"\nSort by:\n1. ID\n2. Marks (High to Low)\n3. Unit\n4. Difficulty\nEnter Sort Choice [1-4]: ";
        int ch;
        if(!take_int(ch) || ch < 1 || ch > 4){
            cout<<"\nInvalid sort choice!\n";
            return;
        }
        bool (*cmp)(const Question&, const Question&) = by_id;
        if(ch == 2) cmp = by_marks;
        else if(ch == 3) cmp = by_unit;
        else if(ch == 4) cmp = by_diff;

        vector<Question> tempQ = Qrec;
        sort(tempQ.begin(), tempQ.end(), cmp);
        showHead("SORTED QUESTIONS", (int)tempQ.size());
        for(size_t i=0;i<tempQ.size();i++){
            cout<<(i+1)<<". "<<tempQ[i]<<endl;
        }
    }

    //-----------------process review queue (FIFO)-----------------
    void doRevQueue(){
        if(rev_q.empty()){
            cout<<"\nReview queue is empty!\n";
            return;
        }
        cout<<"\nQuestions in queue: "<<rev_q.size()<<endl;
        while(!rev_q.empty()){
            string id = rev_q.front();
            rev_q.pop();
            bool ok = false;
            for(auto &q : Qrec){
                if(q.qid == id){
                    ok = true;
                    cout<<"\nReviewing: "<<q<<endl;
                    cout<<"Enter Review Action [a = approve, d = deactivate, s = stop]: ";
                    char op;
                    cin>>op;
                    if(op == 'd' || op == 'D'){
                        q.active = false;
                        logs.push_back("Rejected " + q.qid);
                        saveTxt();
                        cout<<"Deactivated.\n";
                    }else if(op == 's' || op == 'S'){
                        cout<<"Stopped queue review.\n";
                        return;
                    }else{
                        logs.push_back("Approved " + q.qid);
                        cout<<"Approved.\n";
                    }
                    break;
                }
            }
            if(!ok) cout<<"ID "<<id<<" not found.\n";
        }
        cout<<"\nQueue finished!\n";
    }

    void addUsage(const vector<Question> &sel){
        for(const auto &s : sel){
            for(auto &q : Qrec){
                if(q == s) q.used_cnt++;
            }
        }
        saveTxt();
    }

    //-----------------generate coverage & usage report-----------------
    void Report() const {
        if(Qrec.empty()){
            cout<<"\nNo question records found to generate report!\n";
            return;
        }

        int activeCnt = (int)count_if(Qrec.begin(), Qrec.end(), [](const Question &q){ return q.active; });
        int inactiveCnt = (int)Qrec.size() - activeCnt;
        int totalMarks = sum_marks_rec(Qrec, 0);

        map<int, int> unitQuestions;
        map<int, int> unitMarks;
        map<string, int> outcomeCount;

        for(const auto &q : Qrec){
            unitQuestions[q.qunit]++;
            unitMarks[q.qunit] += q.qmark;
            outcomeCount[q.qOut]++;
        }

        auto topQ = max_element(Qrec.begin(), Qrec.end());

        cout<<"\n================ QUESTION BANK REPORT ================\n";
        cout<<"Total Questions   : "<<Qrec.size()<<endl;
        cout<<"Active Questions  : "<<activeCnt<<" ("<<get_pct(activeCnt, (int)Qrec.size())<<"%)"<<endl;
        cout<<"Inactive Questions: "<<inactiveCnt<<endl;
        cout<<"Total Marks       : "<<totalMarks<<endl;
        if(topQ != Qrec.end()){
            cout<<"Highest Mark Q    : "<<topQ->qid<<" ("<<topQ->qmark<<" marks)"<<endl;
        }

        cout<<"\n--- Unit Coverage ---\n";
        for(const auto &u : unitQuestions){
            cout<<"Unit "<<u.first<<" -> Questions: "<<u.second
                <<", Marks: "<<unitMarks[u.first]<<endl;
        }

        cout<<"\n--- Outcome Coverage ---\n";
        for(const auto &o : outcomeCount){
            cout<<"Outcome ["<<o.first<<"] -> Questions: "<<o.second<<endl;
        }

        cout<<"\n--- Question Usage ---\n";
        for(const auto &q : Qrec){
            cout<<"["<<q.qid<<"] Used in "<<q.used_cnt<<" paper(s)"<<endl;
        }
        cout<<"======================================================\n";
    }

    void showInfo() const override {
        Report();
    }

    vector<Question> getQuestions() const {
        return Qrec;
    }

};
int qEdit::q_added_cnt = 0;


//-----------------Friend Function: (Exception Report)=========================
void excepReport(const qEdit &qb, const vector<gen_paper> &paps, const vector<exam_schedule> &schs){
    cout<<"\n================ EXCEPTION REPORT ================\n";
    int cnt = 0;
    if(qb.Qrec.empty()){
        cout<<"Question bank is empty.\n";
    }else{
        cout<<"--- Inactive Questions ---\n";
        int c1 = 0;
        for(const auto &q : qb.Qrec){
            if(!q.active){
                cout<<" * ["<<q.qid<<"] "<<q.qtext<<" (Unit "<<q.qunit<<")\n";
                c1++; cnt++;
            }
        }
        if(c1 == 0) cout<<" None.\n";

        cout<<"--- Unused Questions (0 usage) ---\n";
        int c2 = 0;
        for(const auto &q : qb.Qrec){
            if(q.active && q.used_cnt == 0){
                cout<<" * ["<<q.qid<<"] Sub:"<<q.sub_code<<" | Unit "<<q.qunit<<" | "<<q.qmark<<"m\n";
                c2++; cnt++;
            }
        }
        if(c2 == 0) cout<<" None.\n";

        cout<<"--- Low Availability Units (< 2 active qs) ---\n";
        map<int, int> uMap;
        for(const auto &q : qb.Qrec){
            if(q.active) uMap[q.qunit]++;
        }
        int c3 = 0;
        for(const auto &kv : uMap){
            if(kv.second < 2){
                cout<<" * Unit "<<kv.first<<" has only "<<kv.second<<" active question(s)!\n";
                c3++; cnt++;
            }
        }
        if(c3 == 0) cout<<" None.\n";
    }

    cout<<"--- Draft / Incomplete Papers ---\n";
    int c4 = 0;
    for(const auto &p : paps){
        if(p.status != "Finalized" || p.cur_m < p.tot_m){
            cout<<" * Paper "<<p.p_ver<<" ("<<p.status<<", "<<p.cur_m<<"/"<<p.tot_m<<" marks)\n";
            c4++; cnt++;
        }
    }
    if(c4 == 0) cout<<" None.\n";

    cout<<"--- Cancelled Exam Schedules ---\n";
    int c5 = 0;
    for(const auto &s : schs){
        if(s.status == "Cancelled"){
            cout<<" * Exam "<<s.exam_id<<" (Sub "<<s.sub_code<<", Date "<<s.exam_date<<")\n";
            c5++; cnt++;
        }
    }
    if(c5 == 0) cout<<" None.\n";

    if(cnt == 0 && !qb.Qrec.empty()) cout<<"\nNo exceptions found.\n";
    cout<<"==================================================\n";
}


void savePapTxt(const vector<gen_paper> &paps){
    ofstream qpFile;
    openOut(qpFile, "Generated_Papers.txt");
    for(const auto &p : paps){
        qpFile<<"PAPER|"<<p.p_ver<<"|"<<p.bp_id<<"|"<<p.sub_code<<"|"<<p.cur_m<<"|"<<p.tot_m<<"|"<<p.dur<<"|"<<p.status<<"|"<<p.q_arr.size()<<endl;
        for(const auto &q : p.q_arr){
            qpFile<<"Q|"<<q.qid<<"|"<<q.qtext<<"|"<<q.qmark<<"|"<<q.qunit<<"|"<<q.qDiff<<endl;
        }
    }
    qpFile.close();
}

void loadPapTxt(vector<gen_paper> &paps, const string &fn = "Generated_Papers.txt"){
    ifstream qpFile;
    try{
        openIn(qpFile, fn);
    }catch(const runtime_error &){
        throw;
    }
    paps.clear();
    string ln;
    while(getline(qpFile, ln)){
        if(is_empty_str(ln)) continue;
        stringstream ss(ln);
        string tag;
        getline(ss, tag, '|');
        if(tag == "PAPER"){
            gen_paper p;
            string s1, s2, s3, s4, s5;
            getline(ss, p.p_ver, '|');
            getline(ss, p.bp_id, '|');
            getline(ss, s1, '|');
            getline(ss, s2, '|');
            getline(ss, s3, '|');
            getline(ss, s4, '|');
            getline(ss, p.status, '|');
            getline(ss, s5);
            p.sub_code = stoi(s1);
            p.cur_m = stoi(s2);
            p.tot_m = stoi(s3);
            p.dur = stoi(s4);
            int qn = stoi(s5);
            for(int i=0;i<qn;i++){
                if(!getline(qpFile, ln)) break;
                stringstream sq(ln);
                string qt, m1, u1;
                Question q;
                getline(sq, qt, '|');
                getline(sq, q.qid, '|');
                getline(sq, q.qtext, '|');
                getline(sq, m1, '|');
                getline(sq, u1, '|');
                getline(sq, q.qDiff, '|');
                string oldCogLevel;
                getline(sq, oldCogLevel);
                q.qmark = stoi(m1);
                q.qunit = stoi(u1);
                p.q_arr.push_back(q);
            }
            paps.push_back(p);
        }
    }
    qpFile.close();
}



void checkPapers(vector<gen_paper> &paps){
    if(paps.empty()){
        cout<<"\nNo generated question papers found!\n";
        return;
    }
    showHead("GENERATED PAPERS", (int)paps.size());
    for(size_t i=0;i<paps.size();i++){
        cout<<(i+1)<<". ["<<paps[i].p_ver<<"] BP:"<<paps[i].bp_id<<" | Sub:"<<paps[i].sub_code
            <<" | Marks: "<<paps[i].cur_m<<"/"<<paps[i].tot_m<<" | Status: "<<paps[i].status<<endl;
    }
    cout<<"Enter Paper Number [listed number, or 0 to go back, e.g. 1]: ";
    int ch;
    if(!take_int(ch) || ch == 0) return;
    if(ch < 1 || ch > (int)paps.size()){
        cout<<"\nInvalid choice!\n";
        return;
    }
    gen_paper &p = paps[ch - 1];
    cout<<"\n--- Paper "<<p.p_ver<<" ("<<p.status<<") ---\n";
    for(size_t i=0;i<p.q_arr.size();i++){
        cout<<(i+1)<<". ["<<p.q_arr[i].qid<<"] "<<p.q_arr[i].qtext<<" ("<<p.q_arr[i].qmark<<"m, Unit "<<p.q_arr[i].qunit<<")\n";
    }
    if(p.status == "Draft"){
        cout<<"Finalize Draft Paper? [y = yes, n = no]: ";
        char flg;
        cin>>flg;
        if(flg == 'y' || flg == 'Y'){
            if(p.cur_m < p.tot_m){
                cout<<"\nPaper incomplete ("<<p.cur_m<<"/"<<p.tot_m<<"). Cannot finalize!\n";
                return;
            }
            p.status = "Finalized";
            savePapTxt(paps);
            cout<<"\nPaper "<<p.p_ver<<" Finalized!\n";
        }
    }else{
        cout<<"Paper is already Finalized.\n";
    }
}


//-----------------Qp Generation-----------------
void generateQuestionPaper(qEdit &qbank, const vector<qblueprint> &bpList, vector<gen_paper> &paps){
    vector<Question> qList = qbank.getQuestions();
    if(bpList.empty()){
        cout<<"\nNo blueprints available! Please create a blueprint first.\n";
        return;
    }
    if(qList.empty()){
        cout<<"\nQuestion bank is empty! Please add questions first.\n";
        return;
    }

    cout<<"\nAvailable Blueprints:\n";
    for(size_t i = 0; i < bpList.size(); i++){
        cout<<(i + 1)<<". ["<<bpList[i].bp_id<<"] Sub:"<<bpList[i].sub_code<<" | Total Marks: "<<bpList[i].tot_mark
            <<" | Duration: "<<bpList[i].dur<<" | Difficulty: "<<bpList[i].diff<<endl;
    }

    int bpChoice;
    cout<<"Select Blueprint Number [enter listed number, e.g. 1]: ";
    if(!take_int(bpChoice) || bpChoice < 1 || bpChoice > (int)bpList.size()){
        cout<<"\nInvalid blueprint selection!\n";
        return;
    }

    qblueprint selectedBP = bpList[bpChoice - 1];
    vector<Question> selectedQuestions;
    set<string> usedIds;
    int currentMarks = 0;

    vector<Question> pool;
    for(const auto &q : qList){
        if(q.active && (q.sub_code == 0 || q.sub_code == selectedBP.sub_code)){
            pool.push_back(q);
        }
    }
    if(pool.empty()){
        cout<<"\nNo active questions found for Subject "<<selectedBP.sub_code<<"!\n";
        return;
    }

    // try recursive subset match first
    vector<Question> dPool;
    for(const auto &q : pool){
        if(q.qDiff == selectedBP.diff) dPool.push_back(q);
    }
    vector<Question> recRes;
    if(!dPool.empty() && pick_exact_rec(dPool, 0, selectedBP.tot_mark, recRes)){
        selectedQuestions = recRes;
        for(const auto &q : selectedQuestions) usedIds.insert(q.qid);
        currentMarks = sum_marks_rec(selectedQuestions, 0);
    }else{
        for(size_t i = 0; i < pool.size(); i++){           // Select questions matching difficulty (without duplicates)
            if(pool[i].qDiff == selectedBP.diff){
                if(currentMarks + pool[i].qmark <= selectedBP.tot_mark){
                    if(usedIds.find(pool[i].qid) == usedIds.end()){
                        selectedQuestions.push_back(pool[i]);
                        usedIds.insert(pool[i].qid);
                        currentMarks += pool[i].qmark;
                    }
                }
            }
            if(currentMarks == selectedBP.tot_mark) break;
        }
        if(currentMarks < selectedBP.tot_mark){                  // Fill remaining marks with any other q if needed
            for(size_t i = 0; i < pool.size(); i++){
                if(currentMarks + pool[i].qmark <= selectedBP.tot_mark){
                    if(usedIds.find(pool[i].qid) == usedIds.end()){
                        selectedQuestions.push_back(pool[i]);
                        usedIds.insert(pool[i].qid);
                        currentMarks += pool[i].qmark;
                    }
                }
                if(currentMarks == selectedBP.tot_mark) break;
            }
        }
    }

    if(selectedQuestions.empty()){
        cout<<"\nCould not select any matching active questions!\n";
        return;
    }

    stack<pair<int, Question>> undo_stk; // stack for undo
    char revChoice;  //Preview and review
    do{
        cout<<"\n================ GENERATED QUESTION PAPER PREVIEW ================\n";
        cout<<"Blueprint: "<<selectedBP.bp_id<<" | Target Marks: "<<selectedBP.tot_mark<<" | Current Marks: "<<currentMarks<<" | Duration: "<<selectedBP.dur<<" mins\n";
        for(size_t i = 0; i < selectedQuestions.size(); i++){
            cout<<(i + 1)<<". ["<<selectedQuestions[i].qid<<"] "<<selectedQuestions[i].qtext
                <<" ("<<selectedQuestions[i].qmark<<" Marks | Unit "<<selectedQuestions[i].qunit
                <<" | "<<selectedQuestions[i].qDiff<<")\n";
        }
        if(currentMarks < selectedBP.tot_mark){
            cout<<"Shortfall: "<<(selectedBP.tot_mark - currentMarks)<<" marks.\n";
        }
        cout<<"==================================================================\n";

        cout<<"Enter Action [y = replace, u = undo, n = continue]: ";
        cin>>revChoice;

        if(revChoice == 'y' || revChoice == 'Y'){
            int qNum;
            cout<<"Enter Question Number to Replace [1-"<<selectedQuestions.size()<<", e.g. 1]: ";
            if(!take_int(qNum) || qNum < 1 || qNum > (int)selectedQuestions.size()){
                cout<<"\nInvalid question number!\n";
                continue;
            }
            string newId;
            cout<<"Enter Replacement Question ID [existing active ID, e.g. Q105]: ";
            cin>>newId;

            if(usedIds.find(newId) != usedIds.end()){
                cout<<"\nError: Question already exists in this paper (Duplicate prevented)!\n";
            }else{
                bool found = false;
                for(size_t j = 0; j < qList.size(); j++){
                    if(qList[j].qid == newId && qList[j].active){
                        int newTot = currentMarks - selectedQuestions[qNum - 1].qmark + qList[j].qmark;
                        if(newTot > selectedBP.tot_mark){
                            cout<<"\nError: Replacement exceeds Blueprint Total Marks ("<<newTot<<" > "<<selectedBP.tot_mark<<")!\n";
                            found = true;
                            break;
                        }
                        undo_stk.push({qNum - 1, selectedQuestions[qNum - 1]});
                        usedIds.erase(selectedQuestions[qNum - 1].qid);
                        usedIds.insert(qList[j].qid);
                        selectedQuestions[qNum - 1] = qList[j];
                        currentMarks = sum_marks_rec(selectedQuestions, 0);
                        found = true;
                        cout<<"\nQuestion replaced successfully!\n";
                        break;
                    }
                }
                if(!found){
                    cout<<"\nReplacement Question ID not found or is inactive!\n";
                }
            }
        }else if(revChoice == 'u' || revChoice == 'U'){
            if(undo_stk.empty()){
                cout<<"\nNothing to undo!\n";
            }else{
                auto old = undo_stk.top();
                undo_stk.pop();
                usedIds.erase(selectedQuestions[old.first].qid);
                usedIds.insert(old.second.qid);
                selectedQuestions[old.first] = old.second;
                currentMarks = sum_marks_rec(selectedQuestions, 0);
                cout<<"\nLast replacement undone!\n";
            }
        }
    }while(revChoice == 'y' || revChoice == 'Y' || revChoice == 'u' || revChoice == 'U');

    try{
        string paperVersion;      //save paper
        cout<<"Enter Paper Reference / Version [one word, e.g. QP_V1]: ";
        getWord(paperVersion, "Paper Version");
        if(getIdx(paps, paperVersion, pap_key) != -1){
            throw invalid_argument("Duplicate Paper Version! Choose another name.");
        }

        string st = "Draft";
        if(currentMarks == selectedBP.tot_mark){
            cout<<"Finalize Paper Now? [y = yes, n = no]: ";
            char f;
            cin>>f;
            if(f == 'y' || f == 'Y') st = "Finalized";
        }else{
            cout<<"Paper marks incomplete, saving as Draft.\n";
        }

        gen_paper gp;
        gp.p_ver = paperVersion;
        gp.bp_id = selectedBP.bp_id;
        gp.sub_code = selectedBP.sub_code;
        gp.tot_m = selectedBP.tot_mark;
        gp.cur_m = currentMarks;
        gp.dur = selectedBP.dur;
        gp.status = st;
        gp.q_arr = selectedQuestions;

        paps.push_back(gp);
        savePapTxt(paps);
        qbank.addUsage(selectedQuestions);

        cout<<"\nQuestion Paper ("<<paperVersion<<" - "<<st<<") saved to Generated_Papers.txt!\n";
    }catch(const exception &e){
        cout<<"\nError: "<<e.what()<<endl;
    }
}


void saveAll(const Subject &subj, const Blueprint &bp, const qEdit &qbank, const ExamSchedule &sched, const vector<gen_paper> &paps){
    try{
        subj.saveTxt();
        bp.saveTxt();
        qbank.saveTxt();
        sched.saveTxt();
        savePapTxt(paps);
        cout<<"\nAll data saved to Text files!\n";
    }catch(const exception &e){
        cout<<"\nSave Error: "<<e.what()<<endl;
    }
}

void loadStart(Subject &subj, Blueprint &bp, qEdit &qbank, ExamSchedule &sched, vector<gen_paper> &paps){
    try{ subj.loadTxt(); }catch(const exception &){}
    try{ bp.loadTxt(); }catch(const exception &){}
    try{ qbank.loadTxt(); }catch(const exception &){}
    try{ sched.loadTxt(); }catch(const exception &){}
    try{ loadPapTxt(paps); }catch(const exception &){}
}

void loadMenu(Subject &subj, Blueprint &bp, qEdit &qbank, ExamSchedule &sched, vector<gen_paper> &paps){
    try{
        subj.loadTxt();
        bp.loadTxt();
        qbank.loadTxt();
        sched.loadTxt();
        loadPapTxt(paps);
        cout<<"\nData loaded from Text files!\n";
    }catch(const exception &e){
        cout<<"\nLoad Failed Safely: "<<e.what()<<endl;
    }
}


//-------------------------------Main Function------------------------------------------------
int main(){
    Subject subj;
    Blueprint bp;
    qEdit qbank;
    ExamSchedule sched;
    vector<gen_paper> paps;
    int choice = -1;

    loadStart(subj, bp, qbank, sched, paps);

    do{
        cout<<"\n--- Examination & Question Bank Management System ---\n";
        cout<<"1. Add Subject\n";
        cout<<"2. Create Blueprint\n";
        cout<<"3. Display Blueprints\n";
        cout<<"4. Add Question\n";
        cout<<"5. Edit Question\n";
        cout<<"6. Search Question\n";
        cout<<"7. Deactivate Question\n";
        cout<<"8. Filter Questions\n";
        cout<<"9. Add Exam Schedule\n";
        cout<<"10. Display Exam Schedules\n";
        cout<<"11. Question Bank & Coverage Report\n";
        cout<<"12. Exam Timetable Report\n";
        cout<<"13. Generate Question Paper\n";
        cout<<"14. View Subjects\n";
        cout<<"15. Sort Questions\n";
        cout<<"16. Process Question Review Queue\n";
        cout<<"17. View / Finalize Generated Papers\n";
        cout<<"18. Update / Cancel Exam Schedule\n";
        cout<<"19. Exception Report\n";
        cout<<"20. Save All Data (Text Files)\n";
        cout<<"21. Load Data (Text Files)\n";
        cout<<"0. Exit\n";
        cout<<"Enter Menu Choice [0-21; enter the number of the operation, e.g. 1]: ";
        if(!(cin >> choice)){
            if(cin.eof()) break;
            cin.clear();
            cin.ignore(1000, '\n');
            cout<<"Invalid input! Enter a menu number.\n";
            choice = -1;
            continue;
        }

        switch(choice){
            case 1: subj.addSubject(); break;
            case 2: bp.createBlueprint(subj); break;
            case 3: bp.displayBlueprint(); break;
            case 4: qbank.Add(subj); break;
            case 5: qbank.Edit(subj); break;
            case 6: qbank.Search(); break;
            case 7: qbank.Deactivate(); break;
            case 8: qbank.Filter(); break;
            case 9: sched.addSchedule(subj, paps); break;
            case 10: sched.displaySchedules(); break;
            case 11: qbank.Report(); break;
            case 12: sched.timetableReport(); break;
            case 13: generateQuestionPaper(qbank, bp.getBlueprints(), paps); break;
            case 14: subj.showInfo(); break;
            case 15: qbank.SortQ(); break;
            case 16: qbank.doRevQueue(); break;
            case 17: checkPapers(paps); break;
            case 18: sched.changeSchedStatus(); break;
            case 19: excepReport(qbank, paps, sched.getScheds()); break;
            case 20: saveAll(subj, bp, qbank, sched, paps); break;
            case 21: loadMenu(subj, bp, qbank, sched, paps); break;
            case 0: cout<<"Exiting...\n"; break;
            default: cout<<"Invalid choice! Please try again.\n"; break;
        }
    }while(choice != 0);

    return 0;
}
