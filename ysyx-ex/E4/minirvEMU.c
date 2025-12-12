#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#define READ 1
#define FILE_NAME "sum.bin"
#define MAX_PC 0xfffffff 
#define _EBREAK 0b00000000000100000000000001110011
#define ROM(addr) ROM[(addr)>>2]
#define RAM(addr) RAM[(addr)>>2]
uint32_t ROM[MAX_PC];
uint32_t RAM[MAX_PC];
uint32_t R[16];
uint32_t PC=0;
uint8_t ebreak=0;
void minirv();
void setROM();
enum {ADD,LUI,ADDI,JALR,LW,SW,LBU,SB} op;
void print_binary(unsigned int n) {
    for (int i = sizeof(n) * 8 - 1; i >= 0; i--) {
        putchar((n & (1 << i)) ? '1' : '0');
    }
    putchar('\n');
}
int main(int argc , char* argv[]){
	setROM();
	ROM(0x224)=_EBREAK;
	int i=0;
	while(!ebreak){
		printf("-i=%x-\n",i);
//		getchar();
		minirv();
		i++;
		if(i>=6000) return 0;
	}
	if(R[10]==0) printf("HIT GOOD TRAP\n");
	else printf("HIT BAD TRAP\n");
	return 0;
	//printf("R[10]=%x",R[10]);
}



void minirv(){
	if(PC>=MAX_PC*4) PC=0;
	uint32_t command=ROM(PC);
	if(command==_EBREAK) {ebreak=1;return;}
	uint32_t PCNext=PC+4;
	uint8_t opcode=command&0b1111111;
	uint8_t funct3=(command>>12)&0b111;
	uint8_t funct7=(command>>25)&0b1111111;
	switch(opcode){
		case 0b0000000: //switch(funct){case };break;
		case 0b0010011: switch(funct3){case 0b000:op=ADDI;break;};break;
		case 0b1100111: switch(funct3){case 0b000:op=JALR;break;};break;
		case 0b0110011: {
			if(funct7==0b0000000&&funct3==0b000)op=ADD;
			break;
		}
		case 0b0110111: op=LUI;break;
		case 0b0000011: switch(funct3){case 0b010:op=LW;break;case 0b100:op=LBU;break;};break;
		case 0b0100011: switch(funct3){case 0b010:op=SW;break;case 0b000:op=SB;break;};break;
	}
	uint32_t imm;
	uint8_t rd,rs1,rs2;
	switch(op){
		case ADDI:printf("ADDI  ");
			imm=(signed)command>>20;
			rd=(command>>7)&0b11111;
			rs1=(command>>15)&0b11111;
			//print_binary(imm);
			//print_binary(R[rs1]);
			R[rd]=R[rs1]+imm;
			//printf("ADDI R[%d],R[%d],%d\n",rd,rs1,imm);
			//print_binary(R[rd]);
			break;
		case JALR:
			rd=(command>>7)&0b11111;
			rs1=(command>>15)&0b11111;
			imm=(signed)command>>20;
			R[0]=0;
			PCNext=imm+R[rs1];
			//printf("jalr %d+(R[%d](%x))-->%x\n",imm,rs1,R[rs1],PCNext);
			R[rd]=PC+4;
			break;
		case LUI:printf("LUI  ");
			rd=(command>>7)&0b11111;
			imm=(signed)command>>12<<12;
			R[rd]=imm;
			break;
		case ADD:printf("ADD  ");
			rd=(command>>7)&0b11111;
			rs1=(command>>15)&0b11111;
			rs2=(command>>20)&0b11111;
			R[rd]=R[rs1]+R[rs2];
			break;
		case SW:printf("SW  ");
			imm=(command>>7)&0b11111;
			rs1=(command>>15)&0b11111;
			rs2=(command>>20)&0b11111;
			imm|=((signed)command>>25<<5);
			printf("RAM(%x)=%x R[%d]=%x",imm+R[rs1],RAM(imm+R[rs1]),rs2,R[rs2]);
			RAM(imm+R[rs1])=R[rs2];
			break;
		case LW:printf("LW  ");
			rd=(command>>7)&0b11111;
			rs1=(command>>15)&0b11111;
			imm=(signed)command>>20;
			R[rd]=RAM(R[rs1]+imm);
			break;
		case LBU:printf("LBU  ");
			imm=(signed)command>>20;//printf("\nimm:%x\n",imm);
			rd=(command>>7)&0b11111;//printf("R[%d]=%x\n",rd,R[rd]);
			rs1=(command>>15)&0b11111;//printf("R[%d]=%x\n",rs1,R[rs1]);
			//printf("imm+R[rs1]=%x\n",imm+R[rs1]);
			R[rd]=(RAM(imm+R[rs1])>>(8*((imm+R[rs1])&0b11)))&0b11111111;//printf("R[%d]=%x\n",rd,R[rd]);
			break;
		case SB:printf("SB  ");
			imm=(command>>7)&0b11111;
			rs1=(command>>15)&0b11111;
			rs2=(command>>20)&0b11111;
			imm|=((signed)command>>25<<5);
			printf("RAM(%x)=%x R[%d]=%x %x\n",imm+R[rs1],RAM(imm+R[rs1]),rs2,R[rs2],0b11<<(8*((R[rs1]+imm)&0b11)));
			RAM(imm+R[rs1])=( ( ~(0b11111111<<(8*( (R[rs1]+imm)&0b11) )))  &RAM(imm+R[rs1]))  |  ((R[rs2]&0b11111111)<<(8*((R[rs1]+imm)&0b11)));
			printf("RAM(%x)=%x\n",imm+R[rs1],RAM(imm+R[rs1]));
			break;
	};
	R[0]=0;
	printf("PC:%x |RAM=%x ",PC,RAM(0x51fc4));
	for(int i=0;i<16;i++){printf("[%d]=%x ",i,R[i]);}
	printf("\n");
//	print_binary(R[10]);
	PC=PCNext;
}


void setROM(){
	if(READ==0){
		ROM(0x0)=0x01400513;
		ROM(0x4)=0x010000e7;
		ROM(0x8)=0x00c000e7;
		ROM(0xc)=0x00c00067;
		ROM(0x10)=0xfe250513;
		ROM(0x14)=0x00008067;
	}else{
		FILE *fp=fopen(FILE_NAME,"rb");
		if(fp == NULL) exit(-1);
		uint32_t c;
		uint32_t i=0;
		while(fread(&c,sizeof(uint32_t),1,fp)==1){
			ROM(i)=c;
			RAM(i)=c;
			i+=4;
		}
		fclose(fp);
	}
	printf("%x\n%x\n",ROM(0x0),ROM(0x4));
}
