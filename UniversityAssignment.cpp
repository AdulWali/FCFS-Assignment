#include <iostream>
using namespace std;

struct processes{
	int process_id;
	int arrival_time;
	int start_time;
	int burst_time;
	int complete_time;
	int wating_time;
	int tat_time;
	string Status; // for efficent,delayed,or moderate.
};
int main(){
	int nums;
	do{
		cout<<"How Many Processes You want to perform? ";
		cin>>nums;
		if(nums<=0)cout<<"Wrong Input. number connot be Negative: ";
	}while(nums<=0);
	processes pro[nums];
	
	for(int i=0;i<nums;i++){
		pro[i].process_id= i+1;
		// Arrival_time Validation
	do{
		cout<<"Enter Process P"<<pro[i].process_id <<" of Arrival time >=0: ";
		cin>>pro[i].arrival_time;
		if(pro[i].arrival_time < 0  )cout<<"Arrival Time Connot be Zero: ";
			 
	}while(pro[i].arrival_time<0);
		// Burst Time Validation
	
	do{
		cout<<"Enter Process P"<<pro[i].process_id<<" for Brust Time > 0: ";
		cin>>pro[i].burst_time;
		if(pro[i].burst_time<=0)cout<<"Brust time connot be Zero or Negative: ";
	}while(pro[i].burst_time<=0);
	
		}
	int current_time = 0;
	int cpu_idle = 0;
	float wating_time = 0;
	float tat_time = 0;
	int count_effecient = 0;
	int count_delayed = 0;
	int count_modrate = 0;
	int cpu_idle_time = 0;
	
	
	int Total_burst_time = 0;
	int finish_time = 0;
	float cpu_utilisation = 0;
	
	
	// if cpu is idle.
	for (int i = 0;i<nums;i++){
		if (current_time < pro[i].arrival_time){
			cpu_idle += pro[i].arrival_time - current_time;
			current_time = pro[i].arrival_time;
		};
		//Assign Start Time c_time  ==  Start_time; 
		pro[i].start_time = current_time;
		//completion Time =  arrivalTime + BurstTime;
		pro[i].complete_time = pro[i].burst_time + pro[i].start_time  ;
		// Assign values to TurnAroundTime = completeTIme-ArrivalTime;
		pro[i].tat_time = pro[i].complete_time - pro[i].arrival_time;
		pro[i].wating_time = pro[i].tat_time - pro[i].burst_time;
		
		//OutPut the Following Condition on the following Saneraios.
		
		// if watingTime == o display Effecient else Delayed
		
		
		if(pro[i].wating_time <=2){
			pro[i].Status  = "Efficient";
			count_effecient = count_effecient + 1;
		}
		else if(pro[i].wating_time <= 5){
			pro[i].Status = "Moderate";
			count_modrate++;
		}
		
		else{
			pro[i].Status = "Delayed";
			count_delayed = count_delayed+1;
		};
		
		current_time = pro[i].complete_time;
		wating_time += pro[i].wating_time;
		tat_time += pro[i].tat_time;
		
		
		Total_burst_time += pro[i].burst_time;
		finish_time = pro[i].complete_time - pro[i].arrival_time; 
		int total_time = pro[nums-1].complete_time - pro[0].arrival_time;
		
		float cpu_utilisation = float(total_time - cpu_idle) / ( total_time) * 100;
		
	}
	
	//Pre processes Results Display...
	cout<<"\n\n\t---Part A Result Table (FCFS)---\n\n";
	cout<<"\nProID:\tArrival\tBurst\tStart\tComplete  TurnAT  Wating\tWorkStatus\n";
	cout<<"--------------------------------------------------------------------------\n";
	
	
	for(int i = 0;i<nums;i++){
		cout<<"Pro"<<pro[i].process_id<<":"<<"|\t "<<pro[i].arrival_time<<" \t  "<<pro[i].burst_time<<" \t  "<<pro[i].start_time<<" \t  "<<pro[i].complete_time<<"\t     "<<pro[i].tat_time<<"\t     "<<pro[i].wating_time<<"\t\t"<<pro[i].Status<<"\n"; 
	}

	//Part B Performance Analysis
	
	cout<<"\n\n\t---Part B Performance Analysis---\n\n";
	cout<<"Total Waiting Time:\t|\t"<<wating_time <<"\n";
	cout<<"Average Waiting Time:\t|\t"<<wating_time / nums <<"\n";
	cout<<"Average TurnAroundTime:\t|\t"<<tat_time / nums <<"\n"<<endl<<endl;
	
	//Part C CPU Efficiency....
	
	cout<<"\t---Part C CPU EFFICIENCY---.\n"<<endl;
	cout<<"Total Burst Time: "<<Total_burst_time<<" UNITS"<<endl;
	cout<<"Total Time Span: "<<finish_time<<endl;
	cout<<"CPU Idle Time: "<<endl;
	cout<<"CPU Utilisation: "<<cpu_utilisation<<endl<<endl;
	
	cout<<"\t---Part D CPU Classification Count.---\n\n";
	// part D Cpu Classification
	cout<<"Efficient Processes: "<<count_effecient<<endl;
	cout<<"Moderate Processes: "<<count_modrate<<endl;
	cout<<"Delayed Processes: "<<count_delayed;
	
	
}


