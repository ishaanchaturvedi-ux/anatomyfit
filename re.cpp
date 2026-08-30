#include <iostream>
#include <vector>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <iomanip>
#include <map>
using namespace std;

// =================================================================
// OOP PRINCIPLES USED:
// 1. ENCAPSULATION   - WeatherData hides its fields, exposes getters
// 2. ABSTRACTION     - Analyzer base class hides how analysis works
// 3. INHERITANCE     - TempAnalyzer, RainAnalyzer, etc. extend Analyzer
// 4. POLYMORPHISM    - analyze() is virtual, each subclass overrides it
// =================================================================


// ================= CLASS: WeatherData =================
// ENCAPSULATION: all fields are private, accessed only via public getters
class WeatherData {
    string date, city, windDir;
    float temp, humidity, rainfall, windSpeed, pressure, uv;

public:
    WeatherData(string d, string c, float t, float h, float r,
                float ws, string wd, float p, float u) {
        date = d; city = c; temp = t; humidity = h;
        rainfall = r; windSpeed = ws; windDir = wd;
        pressure = p; uv = u;
    }

    string getCity()     { return city; }
    string getDate()     { return date; }
    float  getTemp()     { return temp; }
    float  getRain()     { return rainfall; }
    float  getWind()     { return windSpeed; }
    float  getPressure() { return pressure; }
    float  getUV()       { return uv; }
    float  getHumidity() { return humidity; }

    void displayRow() {
        cout << "| " << left << setw(12) << date
             << "| " << setw(15) << city
             << "| " << setw(6)  << temp
             << "| " << setw(6)  << humidity
             << "| " << setw(6)  << rainfall
             << "| " << setw(6)  << windSpeed
             << "| " << setw(10) << pressure
             << "| " << setw(4)  << uv << "|\n";
    }

    void writeRow(ofstream &out) {
        out << "| " << left << setw(12) << date
            << "| " << setw(15) << city
            << "| " << setw(6)  << temp
            << "| " << setw(6)  << humidity
            << "| " << setw(6)  << rainfall
            << "| " << setw(6)  << windSpeed
            << "| " << setw(10) << pressure
            << "| " << setw(4)  << uv << "|\n";
    }
};


// ================= GLOBAL =================
vector<WeatherData> dataList;
string currentFile = "weather.csv";


// ================= HELPERS =================
void line() {
    cout << "===============================================================\n";
}

void title(string t) {
    line();
    cout << "                 " << t << endl;
    line();
}

bool checkData() {
    if (dataList.empty()) {
        cout << "\n⚠ Please load CSV first (Option 1)\n";
        return false;
    }
    return true;
}

string toLower(string s) {
    transform(s.begin(), s.end(), s.begin(), ::tolower);
    return s;
}

void tableHeader() {
    cout << "+--------------+-----------------+--------+--------+--------+--------+----------+------+\n";
    cout << "| Date         | City            | Temp   | Hum    | Rain   | Wind   | Pressure | UV   |\n";
    cout << "+--------------+-----------------+--------+--------+--------+--------+----------+------+\n";
}

void tableHeaderFile(ofstream &out) {
    out << "+--------------+-----------------+--------+--------+--------+--------+----------+------+\n";
    out << "| Date         | City            | Temp   | Hum    | Rain   | Wind   | Pressure | UV   |\n";
    out << "+--------------+-----------------+--------+--------+--------+--------+----------+------+\n";
}


// ================= ABSTRACTION + INHERITANCE + POLYMORPHISM =================
// ABSTRACTION:  Analyzer defines a common interface — analyze()
// INHERITANCE:  Each subclass inherits from Analyzer
// POLYMORPHISM: analyze() is virtual — each subclass gives its own output

class Analyzer {
public:
    vector<WeatherData> &data;

    Analyzer(vector<WeatherData> &d) : data(d) {}

    // Pure virtual — every subclass MUST implement this
    virtual void analyze() = 0;

    // Virtual destructor (good practice)
    virtual ~Analyzer() {}
};

// ---- Temperature Analyzer ----
class TempAnalyzer : public Analyzer {
public:
    TempAnalyzer(vector<WeatherData> &d) : Analyzer(d) {}

    void analyze() override {
        float sum=0, mx=-1000, mn=1000;
        string hotCity, coldCity;

        for(auto &d:data){
            sum += d.getTemp();
            if(d.getTemp() > mx){ mx = d.getTemp(); hotCity  = d.getCity(); }
            if(d.getTemp() < mn){ mn = d.getTemp(); coldCity = d.getCity(); }
        }

        title("TEMPERATURE ANALYSIS");
        cout << fixed << setprecision(2);
        cout << "Average Temp  : " << sum/data.size() << " C\n";
        cout << "Highest Temp  : " << hotCity  << " -> " << mx << " C\n";
        cout << "Lowest Temp   : " << coldCity << " -> " << mn << " C\n";
    }
};

// ---- Rainfall Analyzer ----
class RainAnalyzer : public Analyzer {
public:
    RainAnalyzer(vector<WeatherData> &d) : Analyzer(d) {}

    void analyze() override {
        float sum=0, mx=0;
        string rainyDay;

        for(auto &d:data){
            sum += d.getRain();
            if(d.getRain() > mx){ mx = d.getRain(); rainyDay = d.getDate(); }
        }

        title("RAINFALL ANALYSIS");
        cout << fixed << setprecision(2);
        cout << "Total Rainfall  : " << sum << " mm\n";
        cout << "Rainiest Day    : " << rainyDay << " -> " << mx << " mm\n";
    }
};

// ---- Humidity Analyzer ----
class HumidityAnalyzer : public Analyzer {
public:
    HumidityAnalyzer(vector<WeatherData> &d) : Analyzer(d) {}

    void analyze() override {
        float sum=0, mx=-1000, mn=1000;
        string humidCity, dryCity;

        for(auto &d:data){
            sum += d.getHumidity();
            if(d.getHumidity() > mx){ mx = d.getHumidity(); humidCity = d.getCity(); }
            if(d.getHumidity() < mn){ mn = d.getHumidity(); dryCity   = d.getCity(); }
        }

        title("HUMIDITY ANALYSIS");
        cout << fixed << setprecision(2);
        cout << "Average Humidity  : " << sum/data.size() << " %\n";
        cout << "Most Humid City   : " << humidCity << " -> " << mx << " %\n";
        cout << "Least Humid City  : " << dryCity   << " -> " << mn << " %\n";
    }
};

// ---- Wind Analyzer ----
class WindAnalyzer : public Analyzer {
public:
    WindAnalyzer(vector<WeatherData> &d) : Analyzer(d) {}

    void analyze() override {
        float sum=0, mx=-1000;
        string windyCity;

        for(auto &d:data){
            sum += d.getWind();
            if(d.getWind() > mx){ mx = d.getWind(); windyCity = d.getCity(); }
        }

        title("WIND ANALYSIS");
        cout << fixed << setprecision(2);
        cout << "Average Wind Speed : " << sum/data.size() << " km/h\n";
        cout << "Windiest City      : " << windyCity << " -> " << mx << " km/h\n";
    }
};

// ---- UV Analyzer ----
class UVAnalyzer : public Analyzer {
public:
    UVAnalyzer(vector<WeatherData> &d) : Analyzer(d) {}

    void analyze() override {
        float sum=0, mx=-1000;
        string uvCity;

        for(auto &d:data){
            sum += d.getUV();
            if(d.getUV() > mx){ mx = d.getUV(); uvCity = d.getCity(); }
        }

        title("UV INDEX ANALYSIS");
        cout << fixed << setprecision(2);
        cout << "Average UV Index  : " << sum/data.size() << "\n";
        cout << "Highest UV City   : " << uvCity << " -> " << mx << "\n";
    }
};

// ---- Pressure Analyzer ----
class PressureAnalyzer : public Analyzer {
public:
    PressureAnalyzer(vector<WeatherData> &d) : Analyzer(d) {}

    void analyze() override {
        float sum=0;
        for(auto &d:data) sum += d.getPressure();

        title("PRESSURE ANALYSIS");
        cout << fixed << setprecision(2);
        cout << "Average Pressure : " << sum/data.size() << " hPa\n";
    }
};


// ================= MENU =================
void showMenu() {
    title("WEATHER DATA VISUALIZER");

    cout << "1  Load CSV        2  View Data\n";
    cout << "3  Search City     4  Temp Analysis\n";
    cout << "5  Highest Temp    6  Lowest Temp\n";
    cout << "7  Rain Analysis   8  Wind Analysis\n";
    cout << "9  Pressure        10 UV Index\n";
    cout << "11 City Analysis   12 Compare Cities\n";
    cout << "13 Extreme Cities  14 Rainiest Day\n";
    cout << "15 Search Date     16 Summary\n";
    cout << "17 Filter Temp     18 Best Day Per City\n";
    cout << "19 Temp Chart      20 Humidity Analysis\n";
    cout << "21 Date Range      22 Export Results\n";
    cout << "23 Exit\n";

    line();
    cout << "Enter choice -> ";
}


// ================= LOAD =================
void loadCSV() {
    dataList.clear();
    ifstream file(currentFile);
    string ln;

    while (getline(file, ln)) {
        if (ln.empty()) continue;

        stringstream ss(ln);
        string d,c,wd;
        float t,h,r,ws,p,u;
        char comma;

        try {
            getline(ss, d, ',');
            getline(ss, c, ',');
            ss >> t >> comma >> h >> comma >> r >> comma >> ws >> comma;
            getline(ss, wd, ',');
            ss >> p >> comma >> u;

            dataList.push_back(WeatherData(d,c,t,h,r,ws,wd,p,u));
        } catch (...) { continue; }
    }

    title("DATA LOADED SUCCESSFULLY");
    cout << "Total Records: " << dataList.size() << endl;
}


// ================= TABLE =================
void viewData() {
    if (!checkData()) return;

    title("WEATHER DATA TABLE");
    tableHeader();
    for (auto &d : dataList) d.displayRow();
    cout << "+--------------+-----------------+--------+--------+--------+--------+----------+------+\n";
}


// ================= BASIC (uses Analyzer subclasses via polymorphism) =================
void avgTemp() {
    if (!checkData()) return;
    TempAnalyzer ta(dataList);
    ta.analyze();
}

void highTemp() {
    if (!checkData()) return;

    float mx=-1000; string city;
    for(auto &d:dataList)
        if(d.getTemp()>mx){ mx=d.getTemp(); city=d.getCity(); }

    title("HIGHEST TEMPERATURE");
    cout << "Highest: " << city << " -> " << mx << " C\n";
}

void lowTemp() {
    if (!checkData()) return;

    float mn=1000; string city;
    for(auto &d:dataList)
        if(d.getTemp()<mn){ mn=d.getTemp(); city=d.getCity(); }

    title("LOWEST TEMPERATURE");
    cout << "Lowest: " << city << " -> " << mn << " C\n";
}

void totalRain() {
    if (!checkData()) return;
    RainAnalyzer ra(dataList);
    ra.analyze();
}

void windAnalysis() {
    if (!checkData()) return;
    WindAnalyzer wa(dataList);
    wa.analyze();
}

void pressureAnalysis() {
    if (!checkData()) return;
    PressureAnalyzer pa(dataList);
    pa.analyze();
}

void uvAnalysis() {
    if (!checkData()) return;
    UVAnalyzer ua(dataList);
    ua.analyze();
}

void humidityAnalysis() {
    if (!checkData()) return;
    HumidityAnalyzer ha(dataList);
    ha.analyze();
}


// ================= SEARCH =================
void searchCity() {
    if (!checkData()) return;

    string city;
    cout << "Enter city -> "; cin >> city;

    title("SEARCH RESULT");

    bool found=false;
    tableHeader();
    for(auto &d:dataList){
        if(toLower(d.getCity())==toLower(city)){
            d.displayRow();
            found=true;
        }
    }
    cout << "+--------------+-----------------+--------+--------+--------+--------+----------+------+\n";
    if(!found) cout << "No data found!\n";
}

void searchDate() {
    if (!checkData()) return;

    string date;
    cout << "Enter date -> "; cin >> date;

    title("DATE RESULT");

    bool found=false;
    tableHeader();
    for(auto &d:dataList){
        if(d.getDate()==date){
            d.displayRow();
            found=true;
        }
    }
    cout << "+--------------+-----------------+--------+--------+--------+--------+----------+------+\n";
    if(!found) cout << "No data found!\n";
}


// ================= ADVANCED =================
void cityAnalysis() {
    if (!checkData()) return;

    string city;
    cout << "Enter city -> "; cin >> city;

    float sumT=0, mxT=-1000, mnT=1000;
    float sumR=0, mxR=-1000, mnR=1000;
    float sumW=0, mxW=-1000, mnW=1000;
    float sumU=0, mxU=-1000, mnU=1000;
    int c=0;

    for(auto &d:dataList){
        if(toLower(d.getCity())==toLower(city)){
            sumT+=d.getTemp();   mxT=max(mxT,d.getTemp());   mnT=min(mnT,d.getTemp());
            sumR+=d.getRain();   mxR=max(mxR,d.getRain());   mnR=min(mnR,d.getRain());
            sumW+=d.getWind();   mxW=max(mxW,d.getWind());   mnW=min(mnW,d.getWind());
            sumU+=d.getUV();     mxU=max(mxU,d.getUV());     mnU=min(mnU,d.getUV());
            c++;
        }
    }

    title("CITY ANALYSIS: " + city);

    if(c==0){ cout << "No data found for city: " << city << "\n"; return; }

    cout << fixed << setprecision(2);
    cout << "Records Found : " << c << "\n\n";
    cout << "--- Temperature (C) ---\n";
    cout << "  Avg: "<<sumT/c<<"  Max: "<<mxT<<"  Min: "<<mnT<<"\n\n";
    cout << "--- Rainfall (mm) ---\n";
    cout << "  Avg: "<<sumR/c<<"  Max: "<<mxR<<"  Min: "<<mnR<<"\n\n";
    cout << "--- Wind Speed (km/h) ---\n";
    cout << "  Avg: "<<sumW/c<<"  Max: "<<mxW<<"  Min: "<<mnW<<"\n\n";
    cout << "--- UV Index ---\n";
    cout << "  Avg: "<<sumU/c<<"  Max: "<<mxU<<"  Min: "<<mnU<<"\n";
}

void compareCities() {
    if (!checkData()) return;

    string a,b;
    cout << "Enter two cities -> "; cin >> a >> b;

    float t1=0,t2=0,r1=0,r2=0,w1=0,w2=0,u1=0,u2=0;
    int c1=0,c2=0;

    for(auto &d:dataList){
        if(toLower(d.getCity())==toLower(a)){ t1+=d.getTemp(); r1+=d.getRain(); w1+=d.getWind(); u1+=d.getUV(); c1++; }
        if(toLower(d.getCity())==toLower(b)){ t2+=d.getTemp(); r2+=d.getRain(); w2+=d.getWind(); u2+=d.getUV(); c2++; }
    }

    title("CITY COMPARISON: " + a + " vs " + b);

    if(c1==0 || c2==0){ cout << "Data missing for one or both cities!\n"; return; }

    float at1=t1/c1, at2=t2/c2;
    float ar1=r1/c1, ar2=r2/c2;
    float aw1=w1/c1, aw2=w2/c2;
    float au1=u1/c1, au2=u2/c2;

    cout << fixed << setprecision(2);
    cout << left << setw(20)<<"Category" << setw(15)<<a << setw(15)<<b << "Winner\n";
    cout << "------------------------------------------------------------\n";
    cout << setw(20)<<"Avg Temp (C)"       << setw(15)<<at1 << setw(15)<<at2 << (at1>at2?a:b) << "\n";
    cout << setw(20)<<"Avg Rainfall (mm)"  << setw(15)<<ar1 << setw(15)<<ar2 << (ar1>ar2?a:b) << "\n";
    cout << setw(20)<<"Avg Wind (km/h)"    << setw(15)<<aw1 << setw(15)<<aw2 << (aw1>aw2?a:b) << "\n";
    cout << setw(20)<<"Avg UV Index"       << setw(15)<<au1 << setw(15)<<au2 << (au1>au2?a:b) << "\n";
}

void extremeCities() {
    if (!checkData()) return;

    float mxT=-1000, mnT=1000, mxR=-1000, mxW=-1000, mxU=-1000;
    string hotCity, coldCity, rainyCity, windyCity, uvCity;

    for(auto &d:dataList){
        if(d.getTemp()>mxT){ mxT=d.getTemp(); hotCity  =d.getCity(); }
        if(d.getTemp()<mnT){ mnT=d.getTemp(); coldCity =d.getCity(); }
        if(d.getRain()>mxR){ mxR=d.getRain(); rainyCity=d.getCity(); }
        if(d.getWind()>mxW){ mxW=d.getWind(); windyCity=d.getCity(); }
        if(d.getUV()  >mxU){ mxU=d.getUV();   uvCity   =d.getCity(); }
    }

    title("EXTREME CITIES");
    cout << fixed << setprecision(2);
    cout << "Hottest City    : " << hotCity   << " -> " << mxT << " C\n";
    cout << "Coldest City    : " << coldCity  << " -> " << mnT << " C\n";
    cout << "Rainiest City   : " << rainyCity << " -> " << mxR << " mm\n";
    cout << "Windiest City   : " << windyCity << " -> " << mxW << " km/h\n";
    cout << "Highest UV City : " << uvCity    << " -> " << mxU << "\n";
}

void rainiestDay() {
    if (!checkData()) return;

    float mx=0; string day;
    for(auto &d:dataList)
        if(d.getRain()>mx){ mx=d.getRain(); day=d.getDate(); }

    title("RAINIEST DAY");
    cout << "Rainiest Day: " << day << " -> " << mx << " mm\n";
}

void summary() {
    if (!checkData()) return;

    float sum=0, mx=-1000, mn=1000;
    string hotCity, coldCity;

    for(auto &d:dataList){
        sum+=d.getTemp();
        if(d.getTemp()>mx){ mx=d.getTemp(); hotCity =d.getCity(); }
        if(d.getTemp()<mn){ mn=d.getTemp(); coldCity=d.getCity(); }
    }

    title("SUMMARY");
    cout << "Total Records  : " << dataList.size() << "\n";
    cout << "Average Temp   : " << fixed << setprecision(2) << sum/dataList.size() << " C\n";
    cout << "Highest Temp   : " << hotCity  << " -> " << mx << " C\n";
    cout << "Lowest Temp    : " << coldCity << " -> " << mn << " C\n";
}

void filterTemp() {
    if (!checkData()) return;

    float val; char dir;
    cout << "Filter above or below? (a/b) -> "; cin >> dir;
    cout << "Enter temp -> "; cin >> val;

    title("FILTERED DATA");

    bool found=false;
    tableHeader();
    for(auto &d:dataList){
        bool match = (dir=='a'||dir=='A') ? d.getTemp()>val : d.getTemp()<val;
        if(match){ d.displayRow(); found=true; }
    }
    cout << "+--------------+-----------------+--------+--------+--------+--------+----------+------+\n";
    if(!found) cout << "No records matched the filter.\n";
}

void bestDay() {
    if (!checkData()) return;

    map<string, pair<float,string>> cityBest;

    for(auto &d:dataList){
        float score = d.getTemp() + d.getUV() + d.getWind();
        string city = d.getCity();
        if(cityBest.find(city)==cityBest.end() || score < cityBest[city].first)
            cityBest[city] = {score, d.getDate()};
    }

    title("BEST DAY PER CITY");
    cout << left << setw(20)<<"City" << setw(15)<<"Best Date" << "Score\n";
    cout << "--------------------------------------------------\n";
    for(auto &entry:cityBest)
        cout << setw(20)<<entry.first << setw(15)<<entry.second.second
             << fixed << setprecision(2) << entry.second.first << "\n";
}

void dateRangeFilter() {
    if (!checkData()) return;

    string startDate, endDate;
    cout << "Enter start date -> "; cin >> startDate;
    cout << "Enter end date   -> "; cin >> endDate;

    title("DATE RANGE: " + startDate + " to " + endDate);

    bool found=false;
    tableHeader();
    for(auto &d:dataList){
        if(d.getDate()>=startDate && d.getDate()<=endDate){
            d.displayRow();
            found=true;
        }
    }
    cout << "+--------------+-----------------+--------+--------+--------+--------+----------+------+\n";
    if(!found) cout << "No records found in that date range.\n";
}

void exportResults() {
    if (!checkData()) return;

    int choice;
    cout << "\nWhat do you want to export?\n";
    cout << "1 All Data\n2 City Data\n3 Date Range\n";
    cout << "Enter choice -> "; cin >> choice;

    string filename;
    cout << "Enter output filename (e.g. results.txt) -> "; cin >> filename;

    ofstream out(filename);
    if(!out){ cout << "Error: Could not create file!\n"; return; }

    if(choice==1){
        out << "WEATHER DATA EXPORT - ALL RECORDS\n==================================\n\n";
        tableHeaderFile(out);
        for(auto &d:dataList) d.writeRow(out);
        out << "+--------------+-----------------+--------+--------+--------+--------+----------+------+\n";
        out << "\nTotal Records: " << dataList.size() << "\n";
    }
    else if(choice==2){
        string city;
        cout << "Enter city -> "; cin >> city;
        out << "WEATHER DATA EXPORT - CITY: " << city << "\n=====================================\n\n";
        tableHeaderFile(out);
        int count=0;
        for(auto &d:dataList){
            if(toLower(d.getCity())==toLower(city)){ d.writeRow(out); count++; }
        }
        out << "+--------------+-----------------+--------+--------+--------+--------+----------+------+\n";
        out << "\nTotal Records: " << count << "\n";
    }
    else if(choice==3){
        string startDate, endDate;
        cout << "Enter start date -> "; cin >> startDate;
        cout << "Enter end date   -> "; cin >> endDate;
        out << "WEATHER DATA EXPORT - DATE RANGE: " << startDate << " to " << endDate << "\n";
        out << "==================================================\n\n";
        tableHeaderFile(out);
        int count=0;
        for(auto &d:dataList){
            if(d.getDate()>=startDate && d.getDate()<=endDate){ d.writeRow(out); count++; }
        }
        out << "+--------------+-----------------+--------+--------+--------+--------+----------+------+\n";
        out << "\nTotal Records: " << count << "\n";
    }
    else{ cout << "Invalid choice!\n"; out.close(); return; }

    out.close();
    cout << "\n✔ Data exported successfully to: " << filename << "\n";
}


// ================= CHART =================
void tempChart() {
    if (!checkData()) return;

    title("TEMPERATURE BAR CHART");
    for(auto &d:dataList){
        cout << setw(15) << d.getCity() << " | ";
        for(int i=0; i<d.getTemp()/2; i++) cout << "#";
        cout << " " << d.getTemp() << "C\n";
    }
}


// ================= MAIN =================
int main() {
    int ch;

    while(true){
        showMenu();
        cin >> ch;

        switch(ch){
            case 1:  loadCSV();          break;
            case 2:  viewData();         break;
            case 3:  searchCity();       break;
            case 4:  avgTemp();          break;
            case 5:  highTemp();         break;
            case 6:  lowTemp();          break;
            case 7:  totalRain();        break;
            case 8:  windAnalysis();     break;
            case 9:  pressureAnalysis(); break;
            case 10: uvAnalysis();       break;
            case 11: cityAnalysis();     break;
            case 12: compareCities();    break;
            case 13: extremeCities();    break;
            case 14: rainiestDay();      break;
            case 15: searchDate();       break;
            case 16: summary();          break;
            case 17: filterTemp();       break;
            case 18: bestDay();          break;
            case 19: tempChart();        break;
            case 20: humidityAnalysis(); break;
            case 21: dateRangeFilter();  break;
            case 22: exportResults();    break;
            case 23: exit(0);
            default: cout << "Invalid choice!\n";
        }
    }
}