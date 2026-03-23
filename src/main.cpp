
#include <e32std.h>
#include <e32base.h>
#include <mmf/common/mmfcontrollerpluginresolver.h>
#include <aknglobalnote.h>
#include "RomPatcherEngine.h"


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

static void DoMainL()
{

    RPointerArray<HBufC> patchList;
    CleanupResetAndDestroyPushL(patchList);
    RArray<TPatchStatus> patchStatus;
    CleanupClosePushL(patchStatus);
 
    RFs fs;
    User::LeaveIfError(fs.Connect());
    CleanupClosePushL(fs);
    RomPatcherEngine::GetPatchesStatusL(fs, patchList, patchStatus);

    //TBuf <512> msg;

    /*msg.Format(_L("Found %d patches."), patchList.Count());
    ShowNoteL(msg);*/

    for (TInt i = 0; i < patchList.Count(); i++)
    {
	if (patchStatus[i] == EApplied){
	    continue;
	}

	
	if (patchStatus[i] == EIdle)
	{
	    TPtrC patchName = patchList[i]->Des();
	    TRAP_IGNORE(RomPatcherEngine::ApplyPatchL(fs, patchName));

	    //TRAPD(err, RomPatcherEngine::ApplyPatchL(fs, patchName));
	    /*if (err == KErrNone)
	    {
		msg.Format(_L("%S applied."), &patchName);
		ShowNoteL(msg);
	    }
	    else 
	    {
		msg.Format(_L("%S not applied (%d)"), &patchName, err);
		ShowNoteL(msg);
		break;
	    }*/
	} 
   	
    }
    
    CleanupStack::PopAndDestroy(&patchStatus);
    CleanupStack::PopAndDestroy(&patchList);
    CleanupStack::PopAndDestroy(&fs);
}


TInt E32Main() {
    CTrapCleanup *cleanup = CTrapCleanup::New(); 
    TRAPD(err, DoMainL()); 
    /*if (err != KErrNone)
    {
	TRAP_IGNORE(ShowErrorNoteL(err));
    }*/
    delete cleanup;
    return err;
}
