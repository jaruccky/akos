

int a = 5;  // global

static int b = 10;  // local

__attribute__((weak)) int c = 15;  // weak

void default() {}  // default

__attribute__((visibility("hidden"))) void hidden() {}  // hidden

__attribute__((visibility("protected"))) void protected() {}  // protected

int main() {}