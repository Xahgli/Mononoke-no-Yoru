#include "dialogue.h"
 
void DialogueSystem::init(LevelManager& LM) noexcept{
    LM.foreach<SCMPs,STAGs>([&] (Entity& e, CDialogue& d){
        if(!e.hasTag<TPlayer>()){
            if (d.path != ""){
                std::ifstream file(d.path);
                json data = json::parse(file);
                if(!data.is_null()){
                    
                    for(auto& dial : data["dialogues"]){
                        
                        Dialogue nd;
                        nd.text = dial["text"];
                        if (dial.contains("options") && !dial["options"].empty()) {
                            for (const auto& opt : dial["options"]) {
                                DialogueOptions o;
                                o.text = opt["text"];
                                o.nextDial = opt["nextDial"];
                                o.repChange = opt["repChange"];
                                nd.options.push_back(o);
                            }
                        }
                        nd.endsDial = dial["endsDial"];
                        if(dial["repNeeded"] <= d.minRep){
                            d.minRep = dial["repNeeded"];
                        }
                        else if(dial["repNeeded"] >= d.maxRep){
                            d.maxRep = dial["repNeeded"];
                        }
                        nd.repNeeded = dial["repNeeded"];
                        d.dialogues.push_back(nd);

                    }
                }
            }
        }
    });
}
 
void DialogueSystem::changeOption(CDialogue& d){
    if(!d.dialogues[d.dialIndex].options.empty()){
        if(d.nextOpt){
            d.dialogues[d.dialIndex].selOption = (d.dialogues[d.dialIndex].selOption + 1) % d.dialogues[d.dialIndex].options.size();
        }
        else if(d.prevOpt){
            d.dialogues[d.dialIndex].selOption = (d.dialogues[d.dialIndex].selOption - 1 + d.dialogues[d.dialIndex].options.size()) % d.dialogues[d.dialIndex].options.size();
        }
    }
}

void DialogueSystem::nextDial(CDialogue& d, CDialogue& pd){
    if(!d.current->textCompleted){
        d.current->textCompleted = true;
        d.current->charIndex = d.current->text.length();
    }
    else{
        if(d.dialIndex < d.dialogues.size() - 1){
            if(!d.dialogues[d.dialIndex].endsDial){
                if(!d.dialogues[d.dialIndex].options.empty()){
                    pd.reputation += d.dialogues[d.dialIndex].options[d.dialogues[d.dialIndex].selOption].repChange;
                    d.dialIndex = d.dialogues[d.dialIndex].options[d.dialogues[d.dialIndex].selOption].nextDial;
                    d.current->selOption = 0;
                }
                else{
                    d.dialIndex++;
                }

            }
            else{
                pd.dialogueOn = false;
                pd.repChecked = false;
            }
        }
        else{
            pd.dialogueOn = false;
            pd.repChecked = false;
        }

        d.current->charIndex = 0;
        d.current->textCompleted = false;

    }
}

void DialogueSystem::checkReputation(LevelManager& LM, CDialogue& d){
    auto& pl = LM.getEntityByTag<TPlayer>();
    auto& dp = LM.getComponent<CDialogue>(pl);

    int inicio = 0;
    int actual = 0;
    for(auto& dial : d.dialogues){
        if(inicio == 0){
            if((dial.repNeeded == d.minRep) && (dp.reputation <= dial.repNeeded)){
                inicio = actual;
            }
            if((dial.repNeeded == d.maxRep) && (dp.reputation >= dial.repNeeded)){
                inicio = actual;
            }
        }
        actual++;
    }
    dp.repChecked = true;
    d.dialIndex = inicio;
}

void DialogueSystem::update(LevelManager& LM, float delta) noexcept{

    bool hasSeen{false};

    LM.foreach<SCMPs,STAGs>([&] (Entity& e, CDialogue& d){

        if(!e.hasTag<TPlayer>()){
            
            auto& p = LM.getEntityByTag<TPlayer>();
            auto& pd = LM.getComponent<CDialogue>(p);
            auto& m = LM.getSinglentonCMP<CMechanic>();
            
            auto& v = LM.getComponent<CPerception>(e);
            if(v.seen){
                m.canInteract=true;
                if(e.hasTag<TNPC>()){
                    m.seenByNPC = true;
                }
                if(e.hasTag<TSign>()){
                    m.seenBySign = true;
                }
                hasSeen = true;
                if(pd.dialogueOn){
                    d.dialogueOn=true;
                    if(e.hasTag<TNPC>() && !pd.repChecked){
                        if(d.maxRep != d.minRep){
                            checkReputation(LM,d);
                        }
                    }
                    d.current = &d.dialogues[d.dialIndex];
                    //Esto es para que el texto aparezca poco a poco
                    if(!d.current->textCompleted){
                        d.current->ttimer = d.current->ttimer + delta;
                        if(d.current->ttimer >= d.current->tspeed && d.current->charIndex < d.current->text.length()){
                            d.current->ttimer = 0.0f;
                            d.current->charIndex++;
                            if(d.current->charIndex >= d.current->text.length()){
                                d.current->textCompleted = true;
                            }
                        }
                    }
                }
                else{
                    d.dialogueOn=false;
                    d.dialIndex = 0;
                }
                
                if(pd.passDial){
                    nextDial(d,pd);
                    pd.passDial = false;
                }
            
                if(pd.nextOpt){
                    d.nextOpt = true;
                    changeOption(d);
                    d.nextOpt = false;
                    pd.nextOpt = false;
                }
                
                if(pd.prevOpt){
                    d.prevOpt = true;
                    changeOption(d);
                    d.prevOpt = false;
                    pd.prevOpt = false;
                }
            }
            else if(!v.seen && !hasSeen){ 
                if(e.hasTag<TNPC>()) m.seenByNPC = false;
                if(e.hasTag<TSign>()) m.seenBySign = false;
                m.canInteract=false;
            }
        }

    });
}