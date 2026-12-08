/* Initial version: intentionally unsafe */
#define MAX(a, b) a > b ? a : b

/* Example calls that expose the problems:
   int result = 10 * MAX(2, 3);  // expands without grouping
   int i = 4;
   int largest = MAX(i++, 5);   // may evaluate i++ twice
*/
