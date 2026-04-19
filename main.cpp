#include <iostream>
#include <cstdlib>
#include <string>
#include <fstream>

using namespace std;

const int numRegions = 20;

const int maxTurfsPerRegion = 100;
const int minTurfsPerRegion = 1;

const int maxVolunteers = 100;
const int maxScheduled = 100;

const int errorProbDiv = 10000; //Each error uses a 1 out of this prob to happen

fstream output;

void generateTurf(string region, string turf){const int monthLen[12] = {31,28,31,30,31,30,31,31,30,31,30,31};
    for(int week = 0; week < 20; week++){
        int month = 0;
        int day = 5+week*7;
        while(month < 12 && day >= monthLen[month]){
            day -= monthLen[month];
            month++;
        }
        
        string date = "2026-"+to_string(month+1)+"-"+to_string(day);
        
        int numVolunteers = rand()%maxVolunteers;
        int numScheduled = rand()%maxScheduled;
        int numCompleted = numScheduled>0 ? rand()%numScheduled : 0;
        
        if(rand()%errorProbDiv != 0){
            output << region << "," << turf << "," << date << ",Active Volunteers," << numVolunteers << "\n";
            output << region << "," << turf << "," << date << ",Scheduled Action Shifts," << numScheduled << "\n";
            output << region << "," << turf << "," << date << ",Completed Action Shifts," << numCompleted << "\n";
        }
        else{
            switch (rand()%7){
            case 0:
                output << region << "," << turf << "," << date << ",Active Volunteers," << -numVolunteers << "\n";
                output << region << "," << turf << "," << date << ",Scheduled Action Shifts," << numScheduled << "\n";
                output << region << "," << turf << "," << date << ",Completed Action Shifts," << numCompleted << "\n";
                break;
            case 1:
                output << region << "," << turf << "," << date << ",Active Volunteers," << numVolunteers << "\n";
                output << region << "," << turf << "," << date << ",Scheduled Action Shifts," << -numScheduled << "\n";
                output << region << "," << turf << "," << date << ",Completed Action Shifts," << numCompleted << "\n";
                break;
            case 2:
                output << region << "," << turf << "," << date << ",Active Volunteers," << numVolunteers << "\n";
                output << region << "," << turf << "," << date << ",Scheduled Action Shifts," << numScheduled << "\n";
                output << region << "," << turf << "," << date << ",Completed Action Shifts," << -numCompleted << "\n";
                break;
            case 3:
                output << region << "," << turf << "," << date << ",Scheduled Action Shifts," << numScheduled << "\n";
                output << region << "," << turf << "," << date << ",Completed Action Shifts," << numCompleted << "\n";
                break;
            case 4:
                output << region << "," << turf << "," << date << ",Active Volunteers," << numVolunteers << "\n";
                output << region << "," << turf << "," << date << ",Completed Action Shifts," << numCompleted << "\n";
                break;
            case 5:
                output << region << "," << turf << "," << date << ",Active Volunteers," << numVolunteers << "\n";
                output << region << "," << turf << "," << date << ",Scheduled Action Shifts," << numScheduled << "\n";
                break;
            case 6:
                output << region << "," << turf << "," << date << ",Active Volunteers," << numVolunteers << "\n";
                output << region << "," << turf << "," << date << ",Scheduled Action Shifts," << numScheduled << "\n";
                output << region << "," << turf << "," << date << ",Completed Action Shifts," << numCompleted+numScheduled<< "\n";
                break;
            }
        }
    }
    return;
}

void generateRegion(string region){
    int numTurfs = (rand()%(maxTurfsPerRegion-minTurfsPerRegion)) + minTurfsPerRegion;
    for(int turf = 0; turf < numTurfs; turf++){
        string turf_name = "";
        if(turf >= 26){
            turf_name = region + char('A'+turf/26) + char('A' + turf % 26);
        }
        else{
            turf_name = region + char('A'+turf);
        }
        generateTurf(region, turf_name);
    }
    return;
}

int main()
{
    output.open("result.csv", fstream::out | fstream::trunc);
    
    output << "region_name,turf_name,week,metric,value" << endl;
    
    for(int region = 1; region <= numRegions; region++){
        string region_name = to_string(region);
        while(region_name.length() < 2){
            region_name = "0" + region_name;
        }
        region_name = "R"+region_name;
        generateRegion(region_name);
    }
    return 0;
}