#include<iostream>
#include<string>
using namespace std;

string divide(string divident,string divisor){
    int n=divident.length();
    int m=divisor.length();

    for(int i=0;i<n;i++){
        if(divident[i]=='1'){
            if(n-i<m)
              break;
        for(int j=0;j<m;j++){
            if(divisor[j]=='1')
              divident[i+j]=(divident[i+j]=='1')?'0':'1';
        }
       }
    }
    return divident.substr(n-m+1);
}
string encode(string data,string key){
    string zeros(key.length()-1,'0');
    string temp=data+zeros;
    string rem=divide(temp,key);
    return data+rem;
}
bool decode(string encodeData,string key){
    string rem=divide(encodeData,key);
    return rem.find('1')!=string::npos;
}
int main(){
    string data,key,encoded;
    cout<<"Enter key:";
    cin>>key;

    cout<<"Enter binary data:";
    cin>>data;

    encoded=encode(data,key);
    cout<<"Encoded Data: "<<encoded<<endl;

    cout<<"Enter binary encoded data: ";
    cin>>encoded;
    if(decode(encoded,key))
      cout<<"Error in the data"<<endl;
    else 
      cout<<"Data is error free"<<endl;
    return 0;
}
