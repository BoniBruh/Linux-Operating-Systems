#include <stdio.h>
#include <stdlib.h>
#include <dlfcn.h>

int main() {
    // Load the dynamic library:
    void* lib_reverse = dlopen("bin/shared/libreverse.so", RTLD_LAZY);

    // Declare the function pointer:
    void (*fptr_inplace_reverse)(char*);

    // Get the pointer to the function within the library:
    fptr_inplace_reverse = dlsym(lib_reverse, "inplace_reverse");

    // Check for errors
    const char *dlsym_error = dlerror();
    if (dlsym_error) {
        fprintf(stderr, "Error: %s\n", dlsym_error);
        dlclose(lib_reverse);
        return 1;
    }

    // Get user input
    char str[100];
    printf("Enter a string: ");
    scanf("%s", str);

    // Call the function via the function pointer:
    fptr_inplace_reverse(str);

    // Output the reversed string
    printf("Reversed string: %s\n", str);

    // Unload the dynamic library
    dlclose(lib_reverse);

    return 0;
}
