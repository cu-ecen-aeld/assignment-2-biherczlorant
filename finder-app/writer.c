#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <sys/syslog.h>

int main(int argc, char **argv) {
  openlog(NULL, 0, LOG_USER);

  if (argc < 3) {
    syslog(LOG_ERR, "usage: %s <filepath> <string>", argv[0]);
    return 1;
  }

  FILE *writefile = fopen(argv[1], "w");

  if (writefile == NULL) {
    syslog(LOG_ERR, "error while opening the file: %s", strerror(errno));
    return 1;
  }

  syslog(LOG_DEBUG, "Writing %s to %s", argv[2], argv[1]);

  if (fprintf(writefile, "%s", argv[2]) < 0) {
    syslog(LOG_ERR, "error writing to file '%s': %s", argv[1], strerror(errno));
    fclose(writefile);
    return 1;
  }

  if (fclose(writefile) != 0) {
    syslog(LOG_ERR, "error closing file '%s': %s", argv[1], strerror(errno));
    return 1;
  }
}
