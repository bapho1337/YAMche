/* Transaction order for an explicitly confirmed in-place save.
 * The platform adapter holds a read handle denying writers while preparing the replacement.
 * A successful backup is never removed, and only a staged file we created is discarded. */
typedef enum {SAVE_REPLACED=0,SAVE_SOURCE_CHANGED,SAVE_BACKUP_FAILED,SAVE_STAGE_FAILED,SAVE_STAGE_INVALID,SAVE_REPLACE_FAILED} SaveResult;
typedef struct{
 void*ctx;
 int (*sourceMatches)(void*,const B*,size_t);
 int (*writeBackup)(void*,const B*,size_t);
 int (*writeStage)(void*,const B*,size_t);
 int (*stageMatches)(void*,const B*,size_t);
 int (*replace)(void*);
 void (*discardStage)(void*);
} SaveTransaction;
static SaveResult overwriteTransaction(const SaveTransaction*t,const B*original,size_t oldSize,const B*editedBytes,size_t newSize){
 if(!t->sourceMatches(t->ctx,original,oldSize))return SAVE_SOURCE_CHANGED;
 if(!t->writeBackup(t->ctx,original,oldSize))return SAVE_BACKUP_FAILED;
 if(!t->writeStage(t->ctx,editedBytes,newSize))return SAVE_STAGE_FAILED;
 SaveResult r=SAVE_REPLACED;
 if(!t->stageMatches(t->ctx,editedBytes,newSize))r=SAVE_STAGE_INVALID;
 else if(!t->sourceMatches(t->ctx,original,oldSize))r=SAVE_SOURCE_CHANGED;
 else if(!t->replace(t->ctx))r=SAVE_REPLACE_FAILED;
 if(r!=SAVE_REPLACED)t->discardStage(t->ctx);
 return r;
}
