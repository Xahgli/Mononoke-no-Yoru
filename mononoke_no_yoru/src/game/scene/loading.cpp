#include "loading.h"

Loading::Loading(FacadeMan & FM) : Scene(FM)
{

    rendSys.init(FM);



}

// Destructor
Loading::~Loading() { 
    FM.getFacade()->freeResources();
}


void Loading::update(std::stack<InputType> &)
{
    rendSys.update(FM);

    LM.update();
}