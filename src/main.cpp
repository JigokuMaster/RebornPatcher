
#include <e32std.h>
#include <e32base.h>
#include <mmf/common/mmfcontrollerpluginresolver.h>
#include "RomPatcherEngine.h"


#ifdef ENABLE_NOTES
#include <aknglobalnote.h>

static void ShowNoteL(const TDesC &aMsg)
{
    CAknGlobalNote *dialog = NULL;
    
    dialog = CAknGlobalNote::NewL();
    CleanupStack::PushL(dialog);

    dialog->ShowNoteL(EAknGlobalInformationNote, aMsg);
      
    CleanupStack::PopAndDestroy(dialog);
}

static void ShowErrorNoteL(const TInt aError)
{
    TBuf<32> msg(_L("Error "));
    msg.AppendNum(aError);
    ShowNoteL(msg);
}

#endif


static void DoMainL()
{

    CActiveScheduler* scheduler = new (ELeave) CActiveScheduler();
    CleanupStack::PushL(scheduler);
    CActiveScheduler::Install(scheduler);
   
    RPointerArray<HBufC> patchList;
    CleanupResetAndDestroyPushL(patchList);
    RArray<TPatchStatus> patchStatus;
    CleanupClosePushL(patchStatus);
 
    RFs fs;
    User::LeaveIfError(fs.Connect());
    CleanupClosePushL(fs);
    RomPatcherEngine::GetPatchesStatusL(fs, patchList, patchStatus);

#ifdef ENABLE_NOTES

    TBuf <512> msg;
    msg.Format(_L("Found %d patches."), patchList.Count());
    ShowNoteL(msg);
#endif 


    for (TInt i = 0; i < patchList.Count(); i++)
    {
	if (patchStatus[i] == EApplied)
	{
	    continue;
	}

	if (patchStatus[i] == EIdle)
	{
	    TPtrC patchName = patchList[i]->Des();
#ifdef ENABLE_NOTES

	    TRAPD(err, RomPatcherEngine::ApplyPatchL(fs, patchName));

	    if (err == KErrNone)
	    {
		msg.Format(_L("%S applied."), &patchName);
		ShowNoteL(msg);
	    }
	    else 
	    {
		msg.Format(_L("%S not applied (%d)"), &patchName, err);
		ShowNoteL(msg);
	    }
#else 
	    TRAP_IGNORE(RomPatcherEngine::ApplyPatchL(fs, patchName));

#endif

	} 
   	
    }
    
    CleanupStack::PopAndDestroy(&patchStatus);
    CleanupStack::PopAndDestroy(&patchList);
    CleanupStack::PopAndDestroy(&fs);
    User::After(5*1000000);
    CleanupStack::PopAndDestroy(scheduler);
}


TInt E32Main() {
    CTrapCleanup *cleanup = CTrapCleanup::New(); 
    TRAPD(err, DoMainL()); 
#ifdef ENABLE_NOTES
    if (err != KErrNone)
    {
	TRAP_IGNORE(ShowErrorNoteL(err));
    }
#endif
    delete cleanup;
    return err;
}
