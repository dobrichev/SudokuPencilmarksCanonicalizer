#include <dlfcn.h>
#include <iostream>

using Func = int (*)(const char*, char*);

int main() {
	void* lib = dlopen("./patminlexPM.so", RTLD_NOW);
	if (!lib) {
		std::cerr << dlerror() << '\n';
		return 1;
	}
    dlerror(); // Clear any previous error
    auto func = reinterpret_cast<Func>(dlsym(lib, "minlex729"));
    if (const char* error = dlerror()) {
    	std::cerr << error << '\n';
    	dlclose(lib);
    	return 1;
    }
	char line[2000];
	char result[2000];
	while(std::cin.getline(line, sizeof(line))) {
		if(func(line, result)) {
	    	std::cerr << "error in minlex729\n";
	    	dlclose(lib);
	    	return 1;
		}
		printf("%729.729s\n", result);
	}
    dlclose(lib);
	return 0;
}
