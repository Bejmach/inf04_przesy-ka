
#include <cmath>
#include <cstddef>
#include <iostream>
void erastotenes(bool* array, unsigned int size){
	unsigned int limit = std::sqrt(size);
	for (int i=2; i<=limit; i++){
		if(array[i]){
			for (int j=2*i; j<=size; j+=i){
				array[j] = false;
			}
		}
	}
}
void simple_print(bool* array, unsigned int size){
	bool first_print = true;
	for(int i=0; i<size; i++){
		if(array[i]){
			if(!first_print){
				std::cout<<"; ";
			}
			else{
				first_print = false;
			}
			std::cout<<i;
		}
	}
}

bool is_true(unsigned char* array, unsigned int id){
	unsigned char left_shift = id%8;
	unsigned char needed_bit = 0b00000001 << left_shift;
	size_t needed_byte = id/8;
	return ((array[needed_byte] & needed_bit) != 0);
}
void set_value(unsigned char* array, unsigned int id, bool value){
	unsigned char left_shift = id%8;
	unsigned char needed_bit = 0b00000001 << left_shift;
	size_t needed_byte = id/8;
	if(value){
		array[needed_byte] |= 1u<<left_shift;
	}
	else{
		array[needed_byte] &= ~(1u<<left_shift);
	}
}
unsigned char* prepare_char_array(size_t size){
	size_t bit_size = (size+8)/8;
	unsigned char* array = new unsigned char[bit_size]();
	for (int i=0; i<bit_size; i++){
		array[i] = ~array[i];
	}
	set_value(array, 0, false);
	set_value(array, 1, false);
	return array;
}

void extended_erastotenes(unsigned char* array, unsigned int size){
	unsigned int limit = std::sqrt(size);
	for (int i=2; i<=limit; i++){
		if(is_true(array, i)){
			for (int j=i*2; j<=size; j+=i){
				set_value(array, j, false);
			}
		}
	}
}

void byte_print(unsigned char* array, unsigned int size){
	for (int i=0; i<size; i++){
		if(is_true(array, i)){
			std::cout<<"1";
		}
		else{
			std::cout<<"0";
		}
	}
}

void extended_print(unsigned char* array, unsigned int size){
	bool first_print = true;
	for (int i=0; i<size; i++){
		if(is_true(array, i)){
			if(!first_print){
				std::cout<<"; ";
			}
			else{
				first_print = false;
			}
			std::cout<<i;
		}
	}
}

int main(){

	unsigned int size = 100;
	
	std::cout<<"Simple: "<<std::endl;
	bool* bool_array = new bool[size]();
	for(int i=2; i<size; i++){
		bool_array[i] = true;
	}
	erastotenes(bool_array, size);
	simple_print(bool_array, size);

	std::cout<<std::endl<<std::endl<<"Bitwise: "<<std::endl;

	unsigned char* char_array = prepare_char_array(size);
	extended_erastotenes(char_array, size);
	extended_print(char_array, size);
	std::cout<<std::endl;

	return 0;
}
