#include <iostream>
#include <cctype>
#include <fstream>
#include <cstring>

void help() {
	std::cout << "Use \n\tchangefile source_file destination_file\n";
                std::cout << "\t-L - to lower case";
                std::cout << "\t-U - to upper case";
                std::cout << "\t-T - to toggle case";
		std::cout << "\t-Ti - to title case";
}

void toggle_case(std::ifstream & inFile, std::ofstream & outFile){
	int ch;
        while((ch = inFile.get()) != EOF) {
                if(ch >= 'a' && ch <= 'z'){
                        ch = (ch - 'a') + 'A';
                }else if (ch >= 'A' && ch <= 'Z'){
                        ch = (ch - 'A') + 'a';
                }
                outFile.put(ch);
	}
}

void lower_case(std::ifstream & inFile, std::ofstream & outFile){
	int ch;
        while((ch = inFile.get()) != EOF) {
                if (ch >= 'A' && ch <= 'Z'){
                        ch = (ch - 'A') + 'a';
                }
                outFile.put(ch);
        }
}

void upper_case(std::ifstream & inFile, std::ofstream & outFile){
        int ch;
        while((ch = inFile.get()) != EOF) {
                if(ch >= 'a' && ch <= 'z'){
                        ch = (ch - 'a') + 'A';
                }
                outFile.put(ch);
        }
}

void title_case(std::ifstream & inFile, std::ofstream & outFile){
	int ch;
	int n = 1;
	while((ch = inFile.get()) != EOF) {
		if (std::isspace(ch)) {
			n = 1;
		}else if (n == 1 && ch >= 'A' && ch <= 'Z') {
                        n = 0;
		}else if (n == 1 && ch >= 'a' && ch <= 'z') {
			ch = (ch - 'a') + 'A';
			n = 0;
		}else if(n == 0 && ch >= 'A' && ch <= 'Z') {
			ch = (ch - 'A') + 'a';
		}
		outFile.put(ch);
	}
}

int main(int argc, char* argv[]){
	if (argc != 4){
		help();
		return 0;
	}

	const char* inputfilename = argv[2];
	const char* outputfilename = argv[3];

	std::ifstream inFile;
	inFile.open(inputfilename, std::ios_base::binary);
	if (!inFile){
		std::cout << "cannot open file: " << inputfilename << std::endl;
		return 1;
	}

	std::ofstream outFile;
	outFile.open(outputfilename, std::ios_base::binary);
	if (!outFile){
		std::cout << "cannot open file: " << outputfilename << std::endl;
		inFile.close();
		return 2;
	}

	if(strcmp(argv[1], "-L") == 0){
		lower_case(inFile, outFile);
	}else if(strcmp(argv[1], "-U") == 0){
		upper_case(inFile, outFile);
	}else if(strcmp(argv[1], "-T") == 0){
		toggle_case(inFile, outFile);
	}else if(strcmp(argv[1], "-Ti") == 0){
		title_case(inFile, outFile);
	}else{
		help();
	}


	inFile.close();
	outFile.close();
	return 0;
}
