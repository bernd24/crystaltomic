#include <iostream>
#include <fstream>

using namespace std;

char spaces[] = {' ','\n','\r','\t'}; 
char delimiters[] = {'(',')','[',']',',',';',':','+','*','~','-','/','%','<','>','=','!','&','|'}; 

enum state {
	START,
	FIND_MODULE_NAME,
	ADD_MODULE_NAME,
    CLOSE_MODULE_HEADER,
    IN_MODULE,
	ADD_PORT_DIR,
	ADD_PORT_TYPE,
	ADD_PORT_NAME,
	DONE,
    ERROR,
};

enum dir {
    INPUT,
    OUTPUT,
    INOUT,
};

enum type {
    WIRE,
    REG,
};

bool is_delimiter(char c) {
    for (char _c: delimiters) {
        if (_c == c) {
            return true;
        } 
    } 
    return false;
} 

bool is_space(char c) {
    for (char _c: spaces) {
        if (_c == c) {
            return true;
        } 
    } 
    return false;
} 

int main(int argc,char* argv[]) {
	
	ifstream ifs(argv[1]);
	char c;
	string buffer = "";
	state state = START;
    type type;
    dir dir;

	while (state != DONE && state != ERROR) {
		
        switch (state) {

            case START:

                if ((c = ifs.get()) == EOF) {
                    state = DONE;
                } else if (is_delimiter(c)) {
                    state = ERROR;
                } else if (is_space(c)) {
                    if (buffer == "module") {
                        buffer = "";
                        state = FIND_MODULE_NAME;
                    } else {
                        state = ERROR;
                    }
                } else {
                    buffer += c;
                } 

                break;

            case FIND_MODULE_NAME:
                
                if ((c = ifs.get()) == EOF) {
                    state = ERROR;
                } else if (is_delimiter(c)) {
                    state = ERROR;
                } else if (!is_space(c)) {
                    state = ADD_MODULE_NAME;
                } 
                
                break;

            case ADD_MODULE_NAME:

                if ((c = ifs.get()) == EOF) {
                    state = ERROR;
                } else if (is_delimiter(c)) {
                    if (c == '(') {
                        buffer = "";
                        state = ADD_PORT_DIR;
                    } else if (c == ';') {
                        buffer = "";
                        state = IN_MODULE;
                    } else {
                        state = ERROR;
                    } 
                } else if (is_space(c)) {
                    buffer = "";
                    state = CLOSE_MODULE_HEADER;
                } else {
                    buffer += c;
                } 

                break;

            case CLOSE_MODULE_HEADER:

                if ((c = ifs.get()) == EOF) {
                    state = ERROR;
                } else if (is_delimiter(c)) {
                    if (c == '(') {
                        buffer = "";
                        state = ADD_PORT_DIR;
                    } else if (c == ';') {
                        buffer = "";
                        state = IN_MODULE;
                    } else {
                        state = ERROR;
                    } 
                } else if (!is_space(c)) {
                    state = ERROR;
                } 

                break;

            case ADD_PORT_DIR:

                if ((c = ifs.get()) == EOF) {
                    state = ERROR;
                } else if (is_delimiter(c)) {
                    state = ERROR;
                } else if (is_space(c)) {
                    if (buffer == "input") {
                        dir = INPUT;
                        buffer = "";
                        state = FIND_MODULE_NAME;
                    } else {
                        state = ERROR;
                    }
                } else {
                    buffer += c;
                } 

                break;

        }  

    }

	return 0;

}
