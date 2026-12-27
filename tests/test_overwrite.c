/* Test the production transaction sequence through a real temporary filesystem adapter.
 * Windows kernel sharing and rename semantics still require a Windows runtime test. */
#include "../src/core.c"
#include "../src/save_transaction.h"
#include <assert.h>
#include <unistd.h>
#include <fcntl.h>
typedef struct{char source[256],backup[256],stage[256];int fault,checks,discarded,replaced;} Trial;
static int matches(const char*p,const B*b,size_t n){FILE*f=fopen(p,"rb");if(!f)return 0;B*buf=malloc(n?n:1);assert(buf);int ok=fread(buf,1,n,f)==n&&fgetc(f)==EOF&&!memcmp(buf,b,n);free(buf);fclose(f);return ok;}
static int write_new(const char*p,const B*b,size_t n){int fd=open(p,O_CREAT|O_EXCL|O_WRONLY,0600);if(fd<0)return 0;int ok=write(fd,b,n)==(ssize_t)n&&fsync(fd)==0;close(fd);if(!ok)unlink(p);return ok;}
static int sourceMatches(void*ctx,const B*b,size_t n){Trial*t=ctx;t->checks++;if(t->fault==1)return 0;if(t->fault==5&&t->checks==2){assert(unlink(t->source)==0);assert(write_new(t->source,(const B*)"external",8));}return matches(t->source,b,n);}
static int writeBackup(void*ctx,const B*b,size_t n){Trial*t=ctx;return t->fault!=2&&write_new(t->backup,b,n)&&matches(t->backup,b,n);}
static int writeStage(void*ctx,const B*b,size_t n){Trial*t=ctx;return t->fault!=3&&write_new(t->stage,b,n);}
static int stageMatches(void*ctx,const B*b,size_t n){Trial*t=ctx;return t->fault!=4&&matches(t->stage,b,n);}
static int replace(void*ctx){Trial*t=ctx;if(t->fault==6)return 0;assert(matches(t->source,(const B*)"original",8));assert(matches(t->backup,(const B*)"original",8));t->replaced++;return rename(t->stage,t->source)==0;}
static void discardStage(void*ctx){Trial*t=ctx;t->discarded++;assert(unlink(t->stage)==0);}
int main(void){char d[]="/tmp/yamche-overwrite-XXXXXX";assert(mkdtemp(d));Trial t={0};snprintf(t.source,sizeof t.source,"%s/save.oysav",d);snprintf(t.backup,sizeof t.backup,"%s/original.oysav",d);snprintf(t.stage,sizeof t.stage,"%s/staged.tmp",d);
 const B old[]="original",new[]="edited save";SaveResult results[]={SAVE_REPLACED,SAVE_SOURCE_CHANGED,SAVE_BACKUP_FAILED,SAVE_STAGE_FAILED,SAVE_STAGE_INVALID,SAVE_SOURCE_CHANGED,SAVE_REPLACE_FAILED};
 for(int f=0;f<=6;f++){t.fault=f;t.checks=t.discarded=t.replaced=0;assert(write_new(t.source,old,8));SaveTransaction x={&t,sourceMatches,writeBackup,writeStage,stageMatches,replace,discardStage};assert(overwriteTransaction(&x,old,8,new,11)==results[f]);assert(matches(t.source,f==5?(const B*)"external":f?old:new,f?8:11));assert(access(t.stage,F_OK)!=0);assert(t.replaced==(f==0));assert(t.discarded==(f>=4));if(f==1||f==2)assert(access(t.backup,F_OK)!=0);else{assert(matches(t.backup,old,8));unlink(t.backup);}unlink(t.source);}
 /* A pre-existing backup must never be overwritten. */
 assert(write_new(t.source,old,8));assert(write_new(t.backup,(const B*)"keep",4));t.fault=0;SaveTransaction x={&t,sourceMatches,writeBackup,writeStage,stageMatches,replace,discardStage};assert(overwriteTransaction(&x,old,8,new,11)==SAVE_BACKUP_FAILED);assert(matches(t.backup,(const B*)"keep",4)&&matches(t.source,old,8));unlink(t.source);unlink(t.backup);rmdir(d);
 puts("PASS: backup-before-replace, stale source, backup/stage/validation/rename failures, stage cleanup, and preservation of existing backups");
 return 0;
}
