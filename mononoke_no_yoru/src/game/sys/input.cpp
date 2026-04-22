#include "input.h"

void 
userInputSystem::update(LevelManager& LM, const float dt,std::stack<InputType>& inputs) { 

    BlackBoardComponent& bb { LM.getSinglentonCMP<BlackBoardComponent>() };
    auto& dbInfo= LM.getSinglentonCMP<DebugBoardComponent>().showDebugUI;  

    auto& e = LM.getEntityByTag<TPlayer>();
    auto& p = LM.getComponent<CPhysics>(e);
    auto& cc = LM.getComponent<CCooldown>(e);
    auto& mana = LM.getComponent<CMana>(e);
    auto& vida = LM.getComponent<CHealth>(e);
    auto& dial = LM.getComponent<CDialogue>(e);
    auto const& estado = LM.getComponent<CState>(e).currentState;


    auto& m = LM.getSinglentonCMP<CMechanic>();
    
    static SB behaviour { SB::Seek };

    InputType input;

    //------------------------------------------------------------
    // Logica del Buffer jump
    //------------------------------------------------------------
    accumulatedDt += dt;
    if (accumulatedDt >= bufferJump){
        want2jump = false;
        accumulatedDt = 0;
    } 
    if (p.isGrounded && want2jump) {
        p.isJumping = true;
        want2jump = false;
        LM.emit(PlayerJumpEvent{});

    }

    if(dial.dialogueOn){
        while ( !inputs.empty() ) {

            input = inputs.top();

            if(input == InputType::KeyReleased_F || input == InputType::MouseReleased_LEFT){
                m.currentAction = ACT_INTERACT;
            }
            if(input == InputType::KeyReleased_W){
                m.currentAction = ACT_PREVOPTION;
            }
            if(input == InputType::KeyReleased_S){
                m.currentAction = ACT_NEXTOPTION;
            }

            //if ( input == InputType::KeyReleased_ESC)  LM.emit(ExitGameEvent{}, EventScope::GLOBAL);
            
            inputs.pop();
        }

    }
    else{
        p.v_linear = 0.0f;
        float moveY = 0.f;
        float moveX = 0.f;

        while (!inputs.empty()) {
            input = inputs.top();
            if ( estado != State_t::Root) {

                //------------------------------------------------------------------------
                // Mecanicas del jugador
                //------------------------------------------------------------------------
                if (input == InputType::KeyDown_W) moveY -= 1.0f; // Hacia arriba
                if (input == InputType::KeyDown_S) moveY += 1.0f; // Hacia abajo
                if (input == InputType::KeyDown_A) moveX -= 1.0f; // Hacia la izquierda
                if (input == InputType::KeyDown_D) moveX += 1.0f; // Hacia la derecha
                // Verificar si hay movimiento
                bool movement = ((moveX != 0.0f || moveY != 0.0f) && !m.actionOn);
                if (movement != andando) {
                    LM.emit(PlayerMoveEventSound{moveX, moveY, p.v_linear});
                }
                
                if (moveX != 0.0f || moveY != 0.0f) {
                    if( !m.actionOn){
                    p.orientation = std::atan2(moveY, moveX);

                    p.v_linear = p.KMaxVLin;
                } 
                andando = true;
                } else {
                    andando = false;
                }
                
                
                
                
                
                //------------------------------------------------------------------------
                // Salto
                //------------------------------------------------------------------------
                if ( input == InputType::KeyDown_SPACE) {
                    
                    want2jump = true;
                    accumulatedDt = 0;
                }
            }

            //------------------------------------------------------------------------
            // Habilidades
            //------------------------------------------------------------------------

            // Si se presiona el botón izquierdo del ratón
            if ( input == InputType::MouseDown_LEFT && estado != State_t::Root) {
                // Si el modo actual es "MELE", se inicia la acción de carga
                if ( m.currentMode == Modes::MELE && !m.actionOn )         
                    m.currentAction = ACT_CHARGING;
                // Si el modo no es "MELE" y el enfriamiento de disparo está listo, se dispara
                else if( cc[CooldownType::Shoot].isReady() )  
                    m.currentAction = ACT_SHOOT;                       
            }

            // Si se presiona la tecla SHIFT izquierda y el enfriamiento de "Dash" está listo
            if ( input == InputType::KeyDown_LEFT_SHIFT 
                && cc[CooldownType::Dash].isReady())  
                m.currentAction = ACT_DASH;

            // Si el modo actual es "MELE" y se suelta el botón izquierdo del ratón
            if( m.currentMode == Modes::MELE && input == InputType::MouseReleased_LEFT ) 
                m.currentAction = ACT_RELEASE;

            // Si no hay una acción en curso y la acción actual no es "CHARGING"
            if(!m.actionOn && m.currentAction != ACT_CHARGING){
                // Si se suelta la tecla "BLCK_MAYUS" (Bloq Mayús), se alterna entre los modos "MELE" y "RANGE"
                if ( input == InputType::KeyReleased_BLCK_MAYUS) {
                    m.currentMode = m.currentMode == Modes::MELE ? Modes::RANGE : Modes::MELE;
                }

                // Si se suelta la tecla "F" y el jugador puede interactuar
                if ( input == InputType::KeyReleased_F 
                    && (m.seenByChest || m.seenByLckdDoor || m.seenByNPC || m.seenBySwitch || m.seenBySign))  
                        m.currentAction = ACT_INTERACT;

                // Si se presiona el botón derecho del ratón y el enfriamiento del escudo está listo
                if( input == InputType::MouseDown_RIGHT 
                    && cc[CooldownType::Shield].isReady() ) 
                    m.currentAction = ACT_BARRIER;


            }

            //------------------------------------------------------------------------

            //------------------------------------------------------------------------
            // Alt show/hide debbug
            //------------------------------------------------------------------------
            if ( input == InputType::KeyReleased_ALT){
                dbInfo = !dbInfo;
            } 
            //------------------------------------------------------------------------
            // Controlar IA
            //------------------------------------------------------------------------
            if ( input == InputType::KeyDown_P && !bb.tactive ) behaviour = SB::Persue;
            if ( input == InputType::KeyDown_K && !bb.tactive ) behaviour = SB::Avoid;
            if ( input == InputType::KeyDown_E && !bb.tactive ) behaviour = SB::FollowPath;
            if ( input == InputType::KeyDown_L && !bb.tactive ) behaviour = SB::Wandering;

            bb.tx = p.position.x(); 
            bb.ty = p.position.y();
            bb.tz = p.position.z();
            bb.behavior = behaviour; 
            bb.tactive = true ;
            bb.teid =  e.getID();

            //------------------------------------------------------------------------
            // Cambios de escena
            //------------------------------------------------------------------------
            if ( input == InputType::KeyReleased_ESC) {
                LM.emit(ChangeSceneEvent{2}, EventScope::GLOBAL);
                inputs.pop();
                return;

            }

            inputs.pop();
        
        }


    }

}