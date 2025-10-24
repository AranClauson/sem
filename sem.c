#include <err.h>
#include <fcntl.h>
#include <semaphore.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <unistd.h>
#include <getopt.h>
#include <string.h>

const char* cmd = NULL;

//------------------------------------------------------------------------------
// CREATE a new semaphore
static void
sem__create (int argc, char* argv[]) {
  static const char* usage =
    "Usage: %s create [-v|--value=unsigned] [-g|--group] [-o|--other]  /name ...\n"
    "  -v|--value=unsigned  Initial value of the semaphore.\n"
    "  -g|--group           Group writable.\n"
    "  -o|--other           Other writable.\n"
    "  /name                The name of the semaphore.  The leading slash is\n"
    "                       required.  More than one semapore can be created\n"
    "                       with the same permissions and initial value.\n";
     

  static const struct option longopts[] = {
    { "help",  no_argument,       NULL, 'h' },
    { "group", no_argument,       NULL, 'g' },
    { "other", no_argument,       NULL, 'o' },
    { "value", required_argument, NULL, 'v' }};

  char*    name   = NULL;
  int      oflags = O_CREAT | O_EXCL;
  mode_t   mode   = S_IWUSR;
  unsigned init   = 0;

  int ch;
  char unused;
  while((ch = getopt_long(argc, argv, "hgov:", longopts, NULL)) != -1) {
    switch (ch) {
    default:
    case '?':
    case 'h':
      fprintf(stderr, usage, cmd);
      exit(ch == 'h' ? EXIT_SUCCESS : EXIT_FAILURE);
      break;
    case 'g':
      mode |= S_IWGRP;
      break;
    case 'o':
      mode |= S_IWOTH;
      break;
    case 'v':
      if (1 != sscanf(optarg, "%u%c", &init, &unused)) {
        errx(EXIT_FAILURE,
             "%s: initial value must be an unsigned int.\n",
             cmd);
      }
      break;
    }
  }
  argc -= optind;
  argv += optind;
  if (argc == 0) {
    fprintf(stderr, usage, cmd);
    exit(EXIT_FAILURE);
  }
     
  while (argc > 0) {
    sem_t *sem = sem_open(argv[0], oflags, mode, init);
    if (sem == SEM_FAILED) {
      err(EXIT_FAILURE, "sem_open");
    }
    sem_close(sem);
    argc--;
    argv++;
  }
  exit(EXIT_SUCCESS);
}


//------------------------------------------------------------------------------
// UP a semaphore
static void
sem__up (int argc, char* argv[]) {
  static const char* usage =
    "Usage: %s up  /name\n"
    "  -v|--value=unsigned  If the semaphore does not exists, a new\n"
    "                       semaphore with the given name and value is\n"
    "                       created.  It is then increased by one.\n"
    "  -g|--group           If a new semaphore is created, it is group\n"
    "                       readable. Otherwise, this flag has no effect.\n"
    "  -o|--other           If a new semaphore is created, it is other\n" 
    "                       readable. Otherwise, this flag has no effect.\n"
    "  /name  The name of the semaphore.  The leading slash is required.\n";
     
  static const struct option longopts[] = {
    { "help",  no_argument,       NULL, 'h' },
    { "value", required_argument, NULL, 'v' },
    { "group", no_argument,       NULL, 'g' },
    { "other", no_argument,       NULL, 'o' }};

  mode_t   mode   = 0;
  int      oflags = 0;
  int      ch;
  unsigned init   = 0;
  char     unused;
  while((ch = getopt_long(argc, argv, "hgov:", longopts, NULL)) != -1) {
    switch (ch) {
    default:
    case '?':
    case 'h':
      fprintf(stderr, usage, cmd);
      exit(ch == 'h' ? EXIT_SUCCESS : EXIT_FAILURE);
      break;
    case 'g':
      mode |= S_IWGRP;
      break;
    case 'o':
      mode |= S_IWOTH;
      break;
    case 'v':
      mode |= S_IWUSR;
      oflags |= O_CREAT;
      if (1 != sscanf(optarg, "%u%c", &init, &unused)) {
        errx(EXIT_FAILURE,
             "%s: initial value must be an unsigned int.\n",
             cmd);
      }
      break;
    }
  }

  argc -= optind;
  argv += optind;
  if (argc == 0) {
    fprintf(stderr, usage, cmd);
    exit(EXIT_FAILURE);
  }
  
  sem_t *sem = sem_open(argv[0], oflags, mode, init);
  if (sem == SEM_FAILED) {
    err(EXIT_FAILURE, "sem_open");
  }
  if (0 != sem_post(sem)) {
    err(EXIT_FAILURE, "sem_post");
  }
  sem_close(sem);
  exit(EXIT_SUCCESS);
}

//------------------------------------------------------------------------------

// DOWN a semaphore
static void
sem__down (int argc, char* argv[]) {
  static const char* usage =
    "Usage: %s down  /name\n"
    "  -v|--value=unsigned  If the semaphore does not exists, a new\n"
    "                       semaphore with the given name and value is\n"
    "                       created.  It is then decreased by one.\n"
    "  -g|--group           If a new semaphore is created, it is group\n"
    "                       readable. Otherwise, this flag has no effect.\n"
    "  -o|--other           If a new semaphore is created, it is other\n" 
    "                       readable. Otherwise, this flag has no effect.\n"
    "  /name  The name of the semaphore.  The leading slash is required.\n";
    "  /name  The name of the semaphore.  The leading slash is required.\n";
     
  static const struct option longopts[] = {
    { "help",  no_argument,       NULL, 'h' },
    { "value", required_argument, NULL, 'v' },
    { "group", no_argument,       NULL, 'g' },
    { "other", no_argument,       NULL, 'o' }};

  mode_t   mode   = 0;
  int      oflags = 0;
  int      ch;
  unsigned init   = 0;
  char     unused;
  while((ch = getopt_long(argc, argv, "hgov:", longopts, NULL)) != -1) {
    switch (ch) {
    default:
    case '?':
    case 'h':
      fprintf(stderr, usage, cmd);
      exit(ch == 'h' ? EXIT_SUCCESS : EXIT_FAILURE);
      break;
    case 'g':
      mode |= S_IWGRP;
      break;
    case 'o':
      mode |= S_IWOTH;
      break;
    case 'v':
      mode |= S_IWUSR;
      oflags |= O_CREAT;
      if (1 != sscanf(optarg, "%u%c", &init, &unused)) {
        errx(EXIT_FAILURE,
             "%s: initial value must be an unsigned int.\n",
             cmd);
      }
      break;
    }
  }
  
  argc -= optind;
  argv += optind;
  if (argc == 0) {
    fprintf(stderr, usage, cmd);
    exit(EXIT_FAILURE);
  }

  sem_t *sem = sem_open(argv[0], oflags, mode, init);
  if (sem == SEM_FAILED) {
    err(EXIT_FAILURE, "sem_open");
  }
  if (0 != sem_wait(sem)) {
    err(EXIT_FAILURE, "sem_wait");
  }
  sem_close(sem);
  exit(EXIT_SUCCESS);
}

//------------------------------------------------------------------------------
// REMOVE a semaphore

static void
sem__remove (int argc, char* argv[]) {
  static const char* usage =
    "Usage: %s remove  /name\n"
    "  /name  The name of the semaphore.  The leading slash is required.\n";
     
  static const struct option longopts[] = {
    { "help",  no_argument,       NULL, 'h' }};

  int ch;
  while((ch = getopt_long(argc, argv, "h", longopts, NULL)) != -1) {
    switch (ch) {
    default:
    case '?':
    case 'h':
      fprintf(stderr, usage, cmd);
      exit(ch == 'h' ? EXIT_SUCCESS : EXIT_FAILURE);
      break;
    }
  }
  argc -= optind;
  argv += optind;
  if (argc == 0) {
    fprintf(stderr, usage, cmd);
    exit(EXIT_FAILURE);
  }

  if (0 != sem_unlink(argv[0])) {
    err(EXIT_FAILURE, "sem_unlink");
  }
  exit(EXIT_SUCCESS);
}

//------------------------------------------------------------------------------
// General Usage 
static const char* usage =
  "Usage: %s command [optoins] /name\n"
  "  commands  Excatly one of create, remove, up, or down.\n"
  "  /name     The name of the semaphore.  The leading slash is required.\n";

static void
sem__usage (int argc, char* argv[]) {
     
  fprintf(stderr, usage, cmd);

  if ( argv[0] != NULL &&
       (0 == strcmp(argv[0], "-h") ||
        0 == strcmp(argv[0], "--help"))) {
    exit(EXIT_SUCCESS);
  } else {
    exit(EXIT_FAILURE);
  }
}


// Dispatch table
struct {
  const char* name;
  void (*func)(int argc, char* argv[]);
} commands[] = {
  {"create",  sem__create},
  {"up",      sem__up},
  {"down",    sem__down},
  {"remove",  sem__remove},
  {"-h",      sem__usage},
  {"--help",  sem__usage},
  {NULL,      sem__usage}
};

int main(int argc, char* argv[]) {
  cmd = argv[0];

  argc--;
  argv++;

  int i = 0;
  while(NULL != commands[i].name  &&
        (argv[0] == NULL ||
         0 != strcmp(commands[i].name, argv[0]))) {
    ++i;
  }
  commands[i].func(argc, argv);
}
     
     
