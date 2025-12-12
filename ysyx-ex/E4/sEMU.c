#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
uint8_t PC = 0;
uint8_t R[4];
char bin[9];
uint8_t M[16]={
//	0b10001010,
	0b10010000,
	0b10100000,
	0b10110001,
	0b00010111,
	0b00101001,
	0b11001101,
	0b01000010,
	0b11011111
};
void inst_cycle();

void print_binary(unsigned int n) {
    for (int i = sizeof(n) * 8 - 1; i >= 0; i--) {
        putchar((n & (1 << i)) ? '1' : '0');
    }
    putchar('\n');
}
int main(int argc,char* argv[]){
	int i=0;
	if(argc==2) R[0]=atoi(argv[1]);
	while (i<100){
		i++;
		inst_cycle();
	}
//	printf("R0:%d R1:%d R2:%d R3:%d",R[0],R[1],R[2],R[3]);
	return 0;
}

void inst_cycle(){
	if(PC>0b1111) PC=0;
	uint8_t code = M[PC];
	uint8_t opcode = code >> 6;
//	printf("OPCODE:");
//	print_binary(code);
	switch(opcode){
		case 0b00:{//add
			uint8_t rd,rs1,rs2;
			rd=(code>>4)&0b11;
			rs1=(code>>2)&0b11;
			rs2=(code>>0)&0b11;
			R[rd]=R[rs1]+R[rs2];
//			printf("add R[%d](%d)=R[%d]+R[%d]\n",rd,R[rd],rs1,rs2);
			PC++;
			break;}
		case 0b10:{//li
			uint8_t rd=(code>>4)&0b11;
			R[rd]=code&0b1111;
//			printf("li R[%d]=%d",rd,R[rd]);
			PC++;
			break;}
		case 0b01:{//out
			printf("%d\n",R[code&0b11]);
			PC++;
			break;}
		case 0b11:{//bner
			uint8_t addr=(code>>2)&0b1111;
			uint8_t rs2=code&0b11;
			if(R[0]!=R[rs2]) PC=addr;
			else PC++;
			break;}
	}
}
