/* First Monday. Each friend sees a different incident and must make their own call. */
static int decision;
static const char *jobs[]={"Rohit   /   Two alerts, one fault","Amal   /   A missing shift","Gopal   /   The last crate"};
static const char *briefing[]={
 "Vikram: The prototype flags double orders. Can I trust the count?",
 "Supervisor: Payroll says someone skipped work. Check before I sign.",
 "Manager: A client wants a refund. Find the missing delivery."
};
static const char *records[]={
 "Log: order 418, two alerts at 09:07 and 09:09. Same tracking ID.",
 "Roster: S. Devi, staff 162, desk 4. No entry on the main clock.",
 "Manifest: 11 crates on the van, 12 ordered. One still in the cold room."
};
static const char *dispatch[]={
 "Dispatcher: One box, one van. The radio dropped at 09:08 and we retried.",
 "Security: A gate outage at 08:00. I signed staff 162 in on paper.",
 "Driver: The shop opens again at noon. I can make a second trip."
};
static const char *choices[][3]={
 {"Count both alerts as shipments","Group retries by tracking ID and retest","Delete all alerts from this morning"},
 {"Verify the paper record before payroll","Mark an absence immediately","Move the shift to next week"},
 {"Promise all twelve were delivered","Cancel the entire order","Call the client and arrange a noon delivery"}};
static const int solutions[]={2,1,3};
static const char *outcomeText(void){
 if(!g.success)return "Review required. Your lead booked another session tomorrow.";
 return g.index==0?"Vikram invites you to the AI team's next review.":g.index==1?"Devi gets her shift back. Your team invites you to train.":"The last crate arrived. The client asked for you by name.";
}
static int completed(void){return !!g.wages[0]+!!g.wages[1]+!!g.wages[2];}
static int excellent(void){return (g.wages[0]==450)+(g.wages[1]==450)+(g.wages[2]==450);}
static void submitWork(int k){
 if(k==27){decision=0;return;}
 if(k<'1'||k>'3')return;
 g.success=(k-'0')==solutions[g.index];g.bonus=g.success?450:200;
 player()->money+=g.bonus;
 g.wages[g.index]=g.bonus;g.rooms[g.index]=g.rent;g.calls[g.index]=g.missed?-1:1;
 g.stage=18;decision=0;g.time+=3;g.hours+=3;
 dirty=1;saveGame();sound(2);
}
