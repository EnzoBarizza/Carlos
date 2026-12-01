#define predicate(name, boolean, ...) int name(__VA_ARGS__) { return boolean; }

predicate(greater, x > y, int x, int y)

int main() {
    greater(x, y)
}