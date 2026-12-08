#include <stdio.h>

static inline int max_int(int a, int b)
{
    return (a > b) ? a : b;
}

#ifndef MAX
#define MAX(a, b) max_int((a), (b))
#endif

#ifndef ENABLE_DEBUG
#define ENABLE_DEBUG 0
#endif

#ifndef DEBUG_LOG
#if ENABLE_DEBUG
#define DEBUG_LOG(...)                                                     \
    do {                                                                   \
        (void)fprintf(stderr, "[DEBUG] %s:%d (%s): ",                      \
                       __FILE__, __LINE__, __func__);                      \
        (void)fprintf(stderr, __VA_ARGS__);                                \
        (void)fputc('\\n', stderr);                                       \
    } while (0)
#else
#define DEBUG_LOG(...) ((void)0)
#endif
#endif

int main(void)
{
    int i = 4;
    int result = MAX(10 * 2, 15);

    DEBUG_LOG("MAX result = %d", result);
    printf("MAX result: %d\\n", result);

    result = MAX(i++, 5);
    printf("MAX with i++: %d; i after call: %d\\n", result, i);

    return 0;
}
