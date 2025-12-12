#include <stdio.h>
int main(){
	long long int sum=0;
	for(long long int i=1;i<=1000000000;i++){
		sum+=i;
	}
	printf("%lld",sum);
	return 0;
}
