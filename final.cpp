#include <iostream>
#include <string>
#include <iomanip>
#include <fstream>
using namespace std;

class Account{
	int id;	// 變數初始化不要寫在這裡 
	string name;
	
public:
	void w_id(int x){id=x;}
    int r_id(){return id;}
	
    void w_name(string x){name=x;}
    string r_name(){return name;}
};


class TW_Account: public Account{
	int saveBalance,borrowBalance,id;
	TW_Account *ptr;
	
public:
	TW_Account(){	// 在這裡建構子初始化 很重要 
		ptr=NULL;
		saveBalance=0;
		borrowBalance=0;
		id=0;
	}
	
	void *w_ptr(TW_Account *x){ptr=x;}
    TW_Account *r_ptr(){return ptr;}
	
	void w_saveBalance(int x){saveBalance=saveBalance+x;}
    int r_saveBalance(){return saveBalance;}
    
    void w_borrowBalance(int x){borrowBalance=borrowBalance+x;}
    int r_borrowBalance(){return borrowBalance;}
    
    void w_id(int x){id=x+10000;}
    int r_id(){return id;}
};


class JP_Account: public Account{
	int saveBalance,borrowBalance,id;
	JP_Account *ptr;
	
public:
	
	JP_Account(){	// 在這裡建構子初始化 很重要 
		ptr=NULL;
		saveBalance=0;
		borrowBalance=0;
		id=0;
	}
	
	void *w_ptr(JP_Account *x){ptr=x;}
    JP_Account *r_ptr(){return ptr;}
	
	void w_saveBalance(int x){saveBalance=saveBalance+x;}
    int r_saveBalance(){return saveBalance;}
    
    void w_borrowBalance(int x){borrowBalance=borrowBalance+x;}
    int r_borrowBalance(){return borrowBalance;}
    
    void w_id(int x){id=x+20000;}
    int r_id(){return id;}
};


class Bank{
	TW_Account *head_tw;	// 變數初始化不要寫在這裡 
	JP_Account *head_jp;
	double bankBalance;
	
public:

	Bank(){	// 在這裡建構子初始化 很重要 
		head_tw=NULL;
		head_jp=NULL;
		bankBalance=0;
	}
	
	void writebankBalance(double x){bankBalance=x;}
    double readbankBalance(){return bankBalance;}
	
	void *writehead_tw(TW_Account *x){head_tw=x;}
    TW_Account *readhead_tw(){return head_tw;}
    
    void *writehead_jp(JP_Account *x){head_jp=x;}
    JP_Account *readhead_jp(){return head_jp;}
    
    void menu(){
		cout<<endl<<"=== 選單 ========"<<endl;
	    cout<<"(1).新增帳戶資料"<<endl;
	    cout<<"(2).查詢帳戶資料"<<endl;
	    cout<<"(3).用戶存、取錢"<<endl;
	    cout<<"(4).用戶借、還錢"<<endl;
	    cout<<"(5).顯示銀行餘額"<<endl;
	    cout<<"(6).顯示所有資料"<<endl;
	    cout<<"(7).列印所有資料"<<endl;
	    cout<<"(0). 離開 Exit"<<endl;
	    cout<<"請輸入選擇項目？";
	}
	
	void Insertion_tw(int &total){
		TW_Account *p;
		TW_Account *middle;
		int x;
		string s;
	
		if(total<=0){
			head_tw=new TW_Account;
			head_tw->w_ptr(NULL);
			
		    cout<<"請輸入姓名: ";
		    cin.get();
			getline(cin,s);
			head_tw->w_name(s);
			do{
				cout<<"請輸入金錢(TWD): ";
				cin>>x;
				if(x<0) cout<<"不可輸入負數！！"<<endl;
			}while(x<0);
			head_tw->w_saveBalance(x);
			total++;
			head_tw->w_id(total);
		}
		else {
			p=new TW_Account;
			p->w_ptr(NULL);
			
	        cout<<"請輸入姓名: ";
	        cin.get();
			getline(cin,s);
			p->w_name(s);
			do{
				cout<<"請輸入金錢(TWD): ";
				cin>>x;
				if(x<0) cout<<"不可輸入負數！！"<<endl;
			}while(x<0);
			p->w_saveBalance(x);
			total++;
			p->w_id(total);
			
			middle=head_tw;
			do{
				if(middle->r_ptr()!=NULL) middle=middle->r_ptr();
			}while(middle->r_ptr()!=NULL);
			middle->w_ptr(p);
		}
	}
	
	void Insertion_jp(int &total){
		JP_Account *p;
		JP_Account *middle;
		int x;
		string s;
	
		if(total<=0){
			head_jp=new JP_Account;
			head_jp->w_ptr(NULL);
			
		    cout<<"請輸入姓名: ";
		    cin.get();
			getline(cin,s);
			head_jp->w_name(s);
			do{
				cout<<"請輸入金錢(JPY): ";
				cin>>x;
				if(x<0) cout<<"不可輸入負數！！"<<endl;
			}while(x<0);
			head_jp->w_saveBalance(x);
			total++;
			head_jp->w_id(total);
		}
		else {
			p=new JP_Account;
			p->w_ptr(NULL);
			
	        cout<<"請輸入姓名: ";
	        cin.get();
			getline(cin,s);
			p->w_name(s);
			do{
				cout<<"請輸入金錢(JPY): ";
				cin>>x;
				if(x<0) cout<<"不可輸入負數！！"<<endl;
			}while(x<0);
			p->w_saveBalance(x);
			total++;
			p->w_id(total);
			
			middle=head_jp;
			do{
				if(middle->r_ptr()!=NULL) middle=middle->r_ptr();
			}while(middle->r_ptr()!=NULL);
			middle->w_ptr(p);
		}
	}
	
	void Search_tw(int &total, string &s){
		bool yesno=0;
		TW_Account *middle;
		
		if(total<=0) cout<<endl<<"[TW Account內無符合資料！！]"<<endl;
		else {
			middle=head_tw;
			while(middle!=NULL){
				if(s==middle->r_name()){
					cout<<endl<<"[TW Account]"<<endl;
					cout<<"      ID            姓名      存款(台幣)      借款(台幣)"<<endl;
					break;
				} 
				else middle=middle->r_ptr();
			}
			
			middle=head_tw;
			while(middle!=NULL){
				if(s==middle->r_name()){
					cout<<setw(8)<<middle->r_id();
					cout<<setw(16)<<middle->r_name();
			    	cout<<setw(16)<<middle->r_saveBalance();
			    	cout<<setw(16)<<middle->r_borrowBalance()<<endl;
			    	yesno++;
			    	middle=middle->r_ptr();
				}
				else middle=middle->r_ptr();
			}
			if(yesno==0) cout<<endl<<"[TW Account內無符合資料！！]"<<endl;
		}
	}
	
	void Search_jp(int &total, string &s){
		bool yesno=0;
		JP_Account *middle;
		
		if(total<=0) cout<<endl<<"[JP Account內無符合資料！！]"<<endl;
		else {
			middle=head_jp;
			while(middle!=NULL){
				if(s==middle->r_name()){
					cout<<endl<<"[JP Account]"<<endl;
					cout<<"      ID            姓名      存款(日幣)      借款(日幣)"<<endl;
					break;
				} 
				else middle=middle->r_ptr();
			}
			
			middle=head_jp;
			while(middle!=NULL){
				if(s==middle->r_name()){
					cout<<setw(8)<<middle->r_id();
					cout<<setw(16)<<middle->r_name();
			    	cout<<setw(16)<<middle->r_saveBalance();
			    	cout<<setw(16)<<middle->r_borrowBalance()<<endl;
			    	yesno++;
			    	middle=middle->r_ptr();
				}
				else middle=middle->r_ptr();
			}
			if(yesno==0) cout<<endl<<"[JP Account內無符合資料！！]"<<endl;
		}
	}
	
	void CountBankBalance(int total_tw, int total_jp){
		int x=0,y=0;
		TW_Account *middle_tw=head_tw;
		JP_Account *middle_jp=head_jp;
		
		for(int i=0; i<total_tw; i++){
			x = x + middle_tw->r_saveBalance() - middle_tw->r_borrowBalance();
			middle_tw = middle_tw->r_ptr();
		}
		
		for(int i=0; i<total_jp; i++){
			y = y + middle_jp->r_saveBalance() - middle_jp->r_borrowBalance();
			middle_jp = middle_jp->r_ptr();
		}
		
		writebankBalance(x+y*0.2);
	}
	
	void SaveAndWithdraw(int &total_tw, int &total_jp, int &x){
		TW_Account *middle_tw=head_tw;
		JP_Account *middle_jp=head_jp;
		bool yesno=0;
		int action,amount;
		
		CountBankBalance(total_tw, total_jp);
		
		middle_tw=head_tw;
		while(middle_tw!=NULL){
			if(x==middle_tw->r_id()){
				yesno++;
				do{
					cout<<"請選擇操作"<<endl<<"(1).存錢 (2).取錢: ";
					cin>>action;
					if(action<1 || action>2) cout<<"[請選擇1或2！！]"<<endl;
				}while(action<1 || action>2);
				
				if(action==1){
					cout<<"請輸入金錢(TWD): ";
					cin>>amount;
					if(amount>=0) middle_tw->w_saveBalance(amount);
					else cout<<endl<<"[不可輸入負數！！]"<<endl;
				}
				if(action==2){
					cout<<"當前銀行剩餘金錢為: "<<fixed<<setprecision(2)<<bankBalance<<"(TWD)"<<endl;
					cout<<"當前餘額為: "<<middle_tw->r_saveBalance()<<endl;
					cout<<"請輸入金錢(TWD): ";
					cin>>amount;
					if(amount>=0){
						if(amount <= bankBalance){
							if(amount <= middle_tw->r_saveBalance())
								middle_tw->w_saveBalance(-amount);
							else cout<<endl<<"[您的餘額不足！！]"<<endl;
						}
						else cout<<endl<<"[銀行餘額不足！！]"<<endl;
					}
					else cout<<endl<<"[不可輸入負數！！]"<<endl;
				}
				break;
			} 
			else middle_tw=middle_tw->r_ptr();
		}
		
		middle_jp=head_jp; 
		while(middle_jp!=NULL){
			if(x==middle_jp->r_id()){
				yesno++;
				do{
					cout<<"請選擇操作"<<endl<<"(1).存錢 (2).取錢: ";
					cin>>action;
					if(action<1 || action>2) cout<<"[請選擇1或2！！]"<<endl;
				}while(action<1 || action>2);
				
				if(action==1){
					cout<<"請輸入金錢(JPY): ";
					cin>>amount;
					if(amount>=0) middle_jp->w_saveBalance(amount);
					else cout<<endl<<"[不可輸入負數！！]"<<endl;
				}
				if(action==2){
					cout<<"當前銀行剩餘金錢為: "<<fixed<<setprecision(2)<<bankBalance<<"(TWD)"<<endl;
					cout<<"當前餘額為: "<<middle_jp->r_saveBalance()<<endl;
					cout<<"請輸入金錢(JPY): ";
					cin>>amount;
					if(amount>=0){
						if(amount*0.2 <= bankBalance){
							if(amount <= middle_jp->r_saveBalance())
								middle_jp->w_saveBalance(-amount);
							else cout<<endl<<"[您的餘額不足！！]"<<endl;
						} 
						else cout<<endl<<"[銀行餘額不足！！]"<<endl;
					}
					else cout<<endl<<"[不可輸入負數！！]"<<endl;
				}
				break;
			} 
			else middle_jp=middle_jp->r_ptr();
		}
		
		if(yesno==0) cout<<endl<<"[未搜尋到符合ID！！]"<<endl;
	}
	
	void BorrowAndRepay(int &total_tw, int &total_jp, int &x){
		TW_Account *middle_tw=head_tw;
		JP_Account *middle_jp=head_jp;
		bool yesno=0;
		int action,amount;
		
		CountBankBalance(total_tw, total_jp);
		
		middle_tw=head_tw;
		while(middle_tw!=NULL){
			if(x==middle_tw->r_id()){
				yesno++;
				do{
					cout<<"請選擇操作"<<endl<<"(1).借錢 (2).還錢: ";
					cin>>action;
					if(action<1 || action>2) cout<<"[請選擇1或2！！]"<<endl;
				}while(action<1 || action>2);
				
				if(action==1){
					cout<<"當前銀行剩餘金錢為: "<<fixed<<setprecision(2)<<bankBalance<<"(TWD)"<<endl;
					cout<<"請輸入金錢(TWD): ";
					cin>>amount;
					if(amount>=0){
						if(amount <= bankBalance)
							middle_tw->w_borrowBalance(amount);
						else cout<<endl<<"[銀行餘額不足！！]"<<endl;
					}
					else cout<<endl<<"[不可輸入負數！！]"<<endl;
				}
				if(action==2){
					cout<<"當前借金為: "<<middle_tw->r_borrowBalance()<<endl;
					cout<<"請輸入金錢(TWD): ";
					cin>>amount;
					if(amount>=0){
						if(amount <= middle_tw->r_borrowBalance()){
							middle_tw->w_borrowBalance(-amount);
							cout<<endl<<"[還錢完成！！]"<<endl;
						}
						else cout<<endl<<"[你沒借這麼多錢！！]"<<endl;
					}
					else cout<<endl<<"[不可輸入負數！！]"<<endl;
				}
				break;
			} 
			else middle_tw=middle_tw->r_ptr();
		}
		
		middle_jp=head_jp; 
		while(middle_jp!=NULL){
			if(x==middle_jp->r_id()){
				yesno++;
				do{
					cout<<"請選擇操作"<<endl<<"(1).借錢 (2).還錢: ";
					cin>>action;
					if(action<1 || action>2) cout<<"[請選擇1或2！！]"<<endl;
				}while(action<1 || action>2);
				
				if(action==1){
					cout<<"當前銀行剩餘金錢為: "<<fixed<<setprecision(2)<<bankBalance<<"(TWD)"<<endl;
					cout<<"請輸入金錢(JPY): ";
					cin>>amount;
					if(amount>=0){
						if(amount*0.2 <= bankBalance)
							middle_jp->w_borrowBalance(amount);
						else cout<<endl<<"[銀行餘額不足！！]"<<endl;
					}
					else cout<<endl<<"[不可輸入負數！！]"<<endl;
				}
				if(action==2){
					cout<<"當前借金為: "<<middle_jp->r_borrowBalance()<<endl;
					cout<<"請輸入金錢(JPY): ";
					cin>>amount;
					if(amount>=0){
						if(amount <= middle_jp->r_borrowBalance()){
							middle_jp->w_borrowBalance(-amount);
							cout<<endl<<"[還錢完成！！]"<<endl;
						}
						else cout<<endl<<"[你沒借這麼多錢！！]"<<endl;
					}
					else cout<<endl<<"[不可輸入負數！！]"<<endl;
				}
				break;
			} 
			else middle_jp=middle_jp->r_ptr();
		}
		
		if(yesno==0) cout<<endl<<"[未搜尋到符合ID！！]"<<endl;
	}

	void PrintScreen_tw(int &total){
		TW_Account *middle=head_tw;
		
		cout<<endl<<"[TW Account]"<<endl;
		cout<<"      ID            姓名      存款(台幣)      借款(台幣)"<<endl;
	
		if(total<=0) return;
		
		while(middle!=NULL){
			cout<<setw(8)<<middle->r_id();
			cout<<setw(16)<<middle->r_name();
	    	cout<<setw(16)<<middle->r_saveBalance();
	    	cout<<setw(16)<<middle->r_borrowBalance()<<endl;
	    	middle=middle->r_ptr();
		}
	}
	
	void PrintScreen_jp(int &total){
		JP_Account *middle=head_jp;
		
		cout<<endl<<"[JP Account]"<<endl;
		cout<<"      ID            姓名      存款(日幣)      借款(日幣)"<<endl;
	
		if(total<=0) return;
		
		while(middle!=NULL){
			cout<<setw(8)<<middle->r_id();
			cout<<setw(16)<<middle->r_name();
	    	cout<<setw(16)<<middle->r_saveBalance();
	    	cout<<setw(16)<<middle->r_borrowBalance()<<endl;
	    	middle=middle->r_ptr();
		}
	}
	
	void PrintText(){
		TW_Account *middle_tw;
		JP_Account *middle_jp;
		ofstream output("output.txt");	// 定義名稱跟檔案 
		
		output<<"[TW Account]"<<endl;
		output<<"      ID            姓名      存款(台幣)      借款(台幣)"<<endl;
		middle_tw=head_tw;
		while(middle_tw != NULL){
			output<<setw(8)<<middle_tw->r_id();
			output<<setw(16)<<middle_tw->r_name();
			output<<setw(16)<<middle_tw->r_saveBalance();
			output<<setw(16)<<middle_tw->r_borrowBalance()<<endl;
	    	middle_tw=middle_tw->r_ptr();
		}
		
		output<<endl<<"[JP Account]"<<endl;
		output<<"      ID            姓名      存款(日幣)      借款(日幣)"<<endl;
		middle_jp=head_jp;
		while(middle_jp != NULL){
			output<<setw(8)<<middle_jp->r_id();
			output<<setw(16)<<middle_jp->r_name();
			output<<setw(16)<<middle_jp->r_saveBalance();
			output<<setw(16)<<middle_jp->r_borrowBalance()<<endl;
	    	middle_jp=middle_jp->r_ptr();
		}
	}
	
	void load(int &total_tw, int &total_jp){
		TW_Account *middle_tw;
		TW_Account *p_tw;
		JP_Account *middle_jp;
		JP_Account *p_jp;
		string s;
		int x,id;
		ifstream input("data.txt");	// 定義名稱跟檔案 
		
		if(getline(input,s)){
			head_tw=new TW_Account;
			head_tw->w_name(s);
			input>>x;
			head_tw->w_saveBalance(x);
			input>>x;
			head_tw->w_borrowBalance(x);
			id=1;
			head_tw->w_id(id);
			total_tw=1;
		}
		else return;
		
		middle_tw=head_tw;
		while(input.get()){
			getline(input,s);
			if(s!="##"){
				p_tw=new TW_Account;
				p_tw->w_name(s);
				input>>x;
				p_tw->w_saveBalance(x);
				input>>x;
				p_tw->w_borrowBalance(x);
				id++;
				p_tw->w_id(id);
				total_tw++;
				
				middle_tw->w_ptr(p_tw);
				middle_tw=middle_tw->r_ptr();
			}
			else break;
		}
		
		if(getline(input,s)){
			head_jp=new JP_Account;
			head_jp->w_name(s);
			input>>x;
			head_jp->w_saveBalance(x);
			input>>x;
			head_jp->w_borrowBalance(x);
			id=1;
			head_jp->w_id(id);
			total_jp=1;
		}
		else return;
		
		middle_jp=head_jp;
		while(input.get()){
			if(getline(input,s)){
				p_jp=new JP_Account;
				p_jp->w_name(s);
				input>>x;
				p_jp->w_saveBalance(x);
				input>>x;
				p_jp->w_borrowBalance(x);
				id++;
				p_jp->w_id(id);
				total_jp++;
				
				middle_jp->w_ptr(p_jp);
				middle_jp=middle_jp->r_ptr();
			}
			else break;
		}
		input.close();	// 關閉檔案
	}
	
	void save(){
		TW_Account *middle_tw;
		JP_Account *middle_jp;
		ofstream output("data.txt");	// 定義名稱跟檔案 
		
		middle_tw=head_tw;
		while(middle_tw != NULL){
			output<<middle_tw->r_name()<<endl;
			output<<middle_tw->r_saveBalance()<<endl;
			output<<middle_tw->r_borrowBalance()<<endl;
	    	middle_tw=middle_tw->r_ptr();
		}
		
		output<<"##";
		
		middle_jp=head_jp;
		while(middle_jp != NULL){
			output<<endl<<middle_jp->r_name()<<endl;
			output<<middle_jp->r_saveBalance()<<endl;
			output<<middle_jp->r_borrowBalance();
	    	middle_jp=middle_jp->r_ptr();
		}
	    output.close();	// 關閉檔案
	}
};


int main(){
	int select=8, country=0;
	int total_tw=0, total_jp=0;
	int x;
	string s;
	Bank bank;
	
	bank.load(total_tw,total_jp);
	
	do{
		do{
//			cout<<total_tw<<"  "<<total_jp;	//檢查用 
			bank.menu();
			cin>>select;
			if(select<0 || select>7) cout<<endl<<"[請輸入0~7的數字！！]"<<endl;
		}while(select<0 || select>7);
		
		if(select!=0){
			if(select==1){
				do{
					cout<<"請選擇帳戶類別 (1).TW (2).JP : ";
					cin>>country;
					if(country<1 || country>2) cout<<"[請選擇1或2！！]" <<endl;
				}while(country<1 || country>2);
				
				if(country==1) bank.Insertion_tw(total_tw);
				if(country==2) bank.Insertion_jp(total_jp);
			}
			else{
				switch(select){
					case 2:
						cout<<"請輸入欲查詢姓名: ";
						cin.get();
						getline(cin,s);
						bank.Search_tw(total_tw,s);
						bank.Search_jp(total_jp,s);
						break;
					case 3:
						cout<<"請輸入使用者ID: ";
						cin>>x;
						bank.SaveAndWithdraw(total_tw,total_jp,x);
						break;
					case 4:
						cout<<"請輸入使用者ID: ";
						cin>>x;
						bank.BorrowAndRepay(total_tw,total_jp,x);
						break;
					case 5:
						bank.CountBankBalance(total_tw,total_jp);
						cout<<"目前銀行持有金錢: "<<fixed<<setprecision(2)<<bank.readbankBalance()<<endl;
						break;
					case 6:
						bank.PrintScreen_tw(total_tw);
						bank.PrintScreen_jp(total_jp);
						break;
					case 7:
						bank.PrintText();
						cout<<endl<<"[檔案已輸出至output.txt！！]"<<endl;
						break;
				}
			}	
		}
	}while(select!=0);
	
	bank.save();
}
