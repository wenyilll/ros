#include <vector>
#include <iostream>
using namespace std;
int main(){
vector<int>& nums = *(new vector<int>{0,1,2,2,3,0,4,2});
    int val = 2;
    int l=0;
    int count=0;
       for(int i=0;i<nums.size();i++)
       {

        if(nums[i]==val)
        count++;
        else if(nums[i]!=val)
        {
        nums[l]=nums[i];
        l++;
        }
        
       }

for (int i = 0; i < l; i++) 
    {
        cout << nums[i] << " ";
    }
    cout << endl;

}
