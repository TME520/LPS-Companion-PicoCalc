// LPS-114-CHG01: Meal Planner (hidden SPACE mode, fixed deck of 17 cards).
#include "../src/lps_companion.cpp"
#include "save_helpers.h"
#include <cassert>
#include <string>
#include <vector>
#include <cstdio>
using namespace lps;
class Display final:public Platform {
public:
    lps_test::JsonStore stored{};bool exists=false,failSave=false;unsigned saves=0;
    std::array<std::array<char,41>,20> rows{};
    MealCardView card{};bool hasCard=false;
    // LPS-114-CHG02: Meal Planner CSV calls through the storage interface.
    bool failMealCsv=false;unsigned mealExports=0;Date mealDate{};MealDeckState mealDeck{};
    bool exportMealCsv(const Date& date,const MealDeckState& meals)override{
        ++mealExports;mealDate=date;mealDeck=meals;return!failMealCsv;
    }
    void clear()override{for(auto& row:rows)row.fill(0);hasCard=false;}
    void text(int x,int y,const char* text,bool)override{
        assert(x==0&&y>=0&&y%16==0&&y+16<=320);
        assert(std::strlen(text)<=40);
        std::snprintf(rows[y/16].data(),41,"%s",text);
    }
    void alert(int x,int y,const char* value)override{this->text(x,y,value,true);}
    void mealCard(const MealCardView& v)override{card=v;hasCard=true;}
    void present()override{}
    void setPalette(Palette)override{}
    LoadResult load(State& state)override{if(!exists)return LoadResult::Missing;return stored.read(state);}
    bool save(const State& state)override{if(failSave||!stored.write(state))return false;exists=true;++saves;return true;}
    bool exportIcs(const Day&,uint32_t,uint32_t,Language,const State&)override{return true;}
    bool exportWeightCsv(const Day&)override{return true;}
    bool has(int row,const char* utf8)const{char cells[100];displayText(utf8,cells,sizeof cells);return std::strstr(rows[row].data(),cells)!=nullptr;}
    bool has(const char* utf8)const{for(int r=0;r<20;++r)if(has(r,utf8))return true;return false;}
};
// Records the card drawing into a 320x320 frame.
struct Frame final:Canvas {
    static constexpr uint32_t Unset=0xff000000u;
    std::vector<uint32_t> px=std::vector<uint32_t>(320*320,Unset);
    std::vector<std::string> labels;
    void set(int x,int y,uint32_t c){assert(x>=0&&y>=0&&x<320&&y<320);px[std::size_t(y*320+x)]=c;}
    void fill(int x,int y,int w,int h,uint32_t rgb)override{for(int j=0;j<h;++j)for(int i=0;i<w;++i)set(x+i,y+j,rgb);}
    void pixels(int x,int y,int w,const uint32_t* rgb)override{for(int i=0;i<w;++i)set(x+i,y,rgb[i]);}
    void label(int x,int y,const char* latin1,uint32_t,uint32_t bg)override{
        const int n=int(std::strlen(latin1));
        assert(x>=MealCardX+4&&x+n*8<=MealCardX+MealCardW-4);
        for(int j=0;j<16;++j)for(int i=0;i<n*8;++i)set(x+i,y+j,bg);
        labels.push_back(latin1);
    }
    uint32_t at(int x,int y)const{return px[std::size_t(y*320+x)];}
};
struct StringSink final:SaveSink {
    std::string text;bool fail=false;
    bool write(const char* data,std::size_t size)override{if(fail)return false;text.append(data,size);return true;}
};
std::string mealCsv(const MealDeckState& m){StringSink sink;assert(writeMealCsv(m,sink));return sink.text;}
bool grey(uint32_t c){return (c>>16)==((c>>8)&255)&&((c>>8)&255)==(c&255);}
void choose(App& app,Language language){app.key(Tab);app.key('1');app.key(language==Language::French?'2':'1');app.key('4');}
std::vector<unsigned> order(const State& s){return std::vector<unsigned>(s.meals.order.begin(),s.meals.order.begin()+s.meals.playedCount);}
int main(){
    // The deck: 17 cards in three rows, in the agreed order, duplicates separate.
    {
        static_assert(MealCardCount==17,"17 cards");
        unsigned perRow[3]{};for(const MealCard& c:MealDeck)++perRow[unsigned(c.row)];
        assert(perRow[0]==6&&perRow[1]==8&&perRow[2]==3);
        for(unsigned r=0;r<3;++r)for(unsigned i=MealRowFirst[r];i<MealRowFirst[r+1];++i)assert(unsigned(MealDeck[i].row)==r);
        assert(!std::strcmp(MealDeck[0].en,"Coffee (Latte)")&&!std::strcmp(MealDeck[1].en,"Coffee (Black)")&&!std::strcmp(MealDeck[2].en,"Coffee (Black)"));
        assert(!std::strcmp(MealDeck[4].fr,"Thé à la menthe")&&!std::strcmp(MealDeck[6].en,"Light Cheese Wrap")&&!std::strcmp(MealDeck[7].en,"Light Cheese Wrap"));
        assert(!std::strcmp(MealDeck[13].en,"Soup")&&!std::strcmp(MealDeck[14].en,"Blank")&&!std::strcmp(MealDeck[15].fr,"Blank"));
        assert(!std::strcmp(MealDeck[16].en,"Blank")&&!std::strcmp(MealDeck[16].fr,"Blank")&&MealDeck[16].sprite==meal_sprites::Blank);
        // Every label fits inside the card (22 cells) and uses glyphs the LCD can draw.
        for(const MealCard& c:MealDeck)for(const char* t:{c.en,c.fr,c.enPortion,c.frPortion})assert(displayWidth(t)<=22);
        for(const MealCard& c:MealDeck)assert(c.sprite<meal_sprites::Count);
    }
    // SPACE opens the hidden mode from Home; SPACE and ESC go back.
    {
        Display d;App app(d);app.start();
        assert(app.currentScreen()==Screen::Home&&!d.has("Meal")&&!d.has("MEAL")&&!d.hasCard); // no visible menu entry
        app.key(' ');assert(app.currentScreen()==Screen::MealPlanner&&d.hasCard&&d.card.card==0&&d.card.position==0);
        assert(d.has(3,"MEAL PLANNER")&&d.has(4,"Drinks 1/6")&&d.has(4,"17/17 left")&&d.has(19,"Enter:Play")&&d.has(19,"Space/Esc:Back"));
        app.key(' ');assert(app.currentScreen()==Screen::Home&&!d.hasCard);
        app.key(' ');app.key(Escape);assert(app.currentScreen()==Screen::Home);
        // Home keys still work as before after a visit: digits, arrows, Enter.
        app.key('1');assert(app.currentScreen()==Screen::Activities);app.key(Escape);
        app.key(Down);app.key(Down);app.key(Enter);assert(app.currentScreen()==Screen::Weight);app.key(Escape);
        app.key('8');assert(app.currentScreen()==Screen::Finish);app.key(Escape);
        // SPACE in a text entry stays a space; elsewhere it opens the planner (LPS-115-CHG02).
        app.key('3');app.key('n');app.key('a');app.key(' ');app.key('b');assert(app.currentScreen()==Screen::TaskEdit);
        app.key(Enter);assert(!std::strcmp(app.data().tasks[0].name.data(),"a b"));app.key(Escape);
        app.key('1');app.key(' ');assert(app.currentScreen()==Screen::MealPlanner);app.key(' ');assert(app.currentScreen()==Screen::Activities);app.key(Escape);
        assert(d.saves==1); // only the Kanban task was saved; visiting the planner writes nothing
    }
    // Navigation: Left/Right wrap inside a row; Up/Down wrap between rows and keep the column.
    // LPSC117-FEAT02-CHG03: Extra has three cards; Down from the last Food lands
    // on Extra 3/3 (same as DOS v1.17); Up from a drink in column 0 lands on 14.
    {
        Display d;App app(d);app.start();app.key(' ');
        app.key(Up);assert(d.card.card==14&&d.has(4,"Extra 1/3"));
        app.key(Down);assert(d.card.card==0);
        app.key(Left);assert(d.card.card==5&&d.has(4,"Drinks 6/6"));
        app.key(Right);assert(d.card.card==0);
        for(int i=0;i<4;++i)app.key(Right);assert(d.card.card==4);
        app.key(Down);assert(d.card.card==10&&d.has(4,"Food 5/8"));
        app.key(Down);assert(d.card.card==16&&d.has(4,"Extra 3/3")); // column clamped
        app.key(Down);assert(d.card.card==2&&d.has(4,"Drinks 3/6")); // wraps to the first row
        app.key(Up);assert(d.card.card==16);
        app.key(Up);assert(d.card.card==8);
        app.key(Up);assert(d.card.card==2);
        // Extra wraps on 14-16.
        app.key(Up);app.key(Right);assert(d.card.card==14&&d.has(4,"Extra 1/3"));
        app.key(Right);assert(d.card.card==15&&d.has(4,"Extra 2/3"));
        app.key(Right);assert(d.card.card==16);
        app.key(Left);assert(d.card.card==15);
        app.key(Down);app.key(Down);app.key(Left);assert(d.card.card==6&&d.has(4,"Food 1/8"));
        app.key(Left);assert(d.card.card==13&&d.has(4,"Food 8/8"));
        app.key(Down);assert(d.card.card==16&&d.has(4,"Extra 3/3"));
        assert(d.saves==0);
    }
    // ENTER plays (greyed, counted, saved at once); ENTER again puts the card back.
    {
        Display d;App app(d);app.start();app.key(' ');
        app.key(Enter);assert(d.card.position==1&&d.saves==1&&order(app.data())==std::vector<unsigned>{0});
        assert(d.has(3,"PLAYED #1")&&d.has(4,"16/17 left")&&d.has(19,"Enter:Put back"));
        app.key(Right);app.key(Enter);app.key(Down);app.key(Enter);app.key(Down);app.key(Enter);
        assert(order(app.data())==(std::vector<unsigned>{0,1,7,15}));assert(d.has(4,"13/17 left")&&d.has(3,"PLAYED #4"));
        // Put back the second card played: later plays move up.
        app.key(Up);app.key(Up);assert(d.card.card==1&&d.card.position==2);
        app.key(Enter);assert(d.card.position==0&&order(app.data())==(std::vector<unsigned>{0,7,15})&&d.has(4,"14/17 left")&&!d.has(3,"PLAYED"));
        app.key(Enter);assert(d.card.position==4&&order(app.data())==(std::vector<unsigned>{0,7,15,1}));
        // Both coffees (Black) are separate cards.
        app.key(Right);app.key(Enter);assert(order(app.data())==(std::vector<unsigned>{0,7,15,1,2}));
        // Reopening lands on the first card still in the deck.
        app.key(Escape);app.key(' ');assert(d.card.card==3&&d.card.position==0);
        // All 17 played: 0/17 left; reopening shows the first card.
        for(unsigned i=0;i<MealCardCount;++i){app.key(Escape);app.key(' ');if(!d.card.position)app.key(Enter);}
        assert(app.data().meals.playedCount==17&&d.has(4,"0/17 left"));
        app.key(Escape);app.key(' ');assert(d.card.card==0&&d.card.position==1);
        // French labels.
        app.key(Escape);choose(app,Language::French);app.key(' ');
        assert(d.card.language==Language::French&&d.has(3,"PLANIFICATEUR DE REPAS")&&d.has(3,"JOUÉE #1")&&d.has(4,"Boissons 1/6")&&d.has(4,"0/17 restantes"));
        assert(d.has(19,"Entrée:Remettre")&&d.has(17,"Haut/Bas"));
        app.key(Down);assert(d.has(4,"Nourriture 1/8"));
    }
    // Persistence: the deck and its order survive a restart; the JSON holds the order.
    {
        Display d;
        {App app(d);app.start();app.key(' ');app.key(Down);app.key(Right);app.key(Right);app.key(Enter);app.key(Up);app.key(Enter);app.key(Left);app.key(Enter);}
        assert(d.stored.text().find("\"meals\":{\"played\":[8,2,1]}")!=std::string::npos);
        {State s;assert(d.stored.check(s)==SaveCheck::Valid&&order(s)==(std::vector<unsigned>{8,2,1}));}
        App again(d);again.start();assert(order(again.data())==(std::vector<unsigned>{8,2,1}));
        again.key(' ');assert(d.card.card==0);
        // A v1.13 (schema 2) save without "meals" loads with a full deck.
        std::string json=d.stored.text();const auto at=json.find(",\n\"meals\"");assert(at!=std::string::npos);
        json.erase(at,json.find("}",at)+1-at);assert(json.find("meals")==std::string::npos);
        d.stored.assign(json);App old(d);old.start();assert(old.data().meals.playedCount==0&&old.currentScreen()==Screen::Home);
        old.key(' ');old.key(Enter);assert(order(old.data())==std::vector<unsigned>{0});
        // Unknown keys inside "meals" are skipped; bad indices or duplicates are damage.
        auto variant=[&](const char* meals){
            std::string j=d.stored.text();const auto m=j.find("\"meals\":");const auto end=j.find("}",j.find("]",m))+1;
            j.replace(m,end-m,meals);lps_test::JsonStore probe;probe.assign(j);State s;return std::make_pair(probe.check(s),order(s));
        };
        assert(variant("\"meals\":{\"later\":[1,{\"x\":2}],\"played\":[3,1]}")==std::make_pair(SaveCheck::Valid,std::vector<unsigned>{3,1}));
        assert(variant("\"meals\":{}").first==SaveCheck::Valid);
        MealDeckState ignored;ignored.playedCount=1;ignored.order[0]=0;toggleMealCard(ignored,17);
        assert(ignored.playedCount==1&&ignored.order[0]==0);
        assert(variant("\"meals\":{\"played\":[16]}").first==SaveCheck::Valid);
        assert(variant("\"meals\":{\"played\":[17]}").first==SaveCheck::Damaged);
        assert(variant("\"meals\":{\"played\":[-1]}").first==SaveCheck::Damaged);
        assert(variant("\"meals\":{\"played\":[2,2]}").first==SaveCheck::Damaged);
        assert(variant("\"meals\":{\"played\":[\"2\"]}").first==SaveCheck::Damaged);
        assert(variant("\"meals\":{\"played\":[1.5]}").first==SaveCheck::Damaged);
        assert(variant("\"meals\":[]").first==SaveCheck::Damaged);
        assert(variant("\"meals\":{\"played\":[0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15]}").first==SaveCheck::Valid);
        assert(variant("\"meals\":{\"played\":[0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16]}").first==SaveCheck::Valid);
        assert(SaveSchemaVersion==2);
    }
    // A failed save rolls the play back; a damaged save blocks plays; archive view refuses SPACE.
    {
        Display d;App app(d);app.start();app.key(' ');d.failSave=true;
        app.key(Enter);assert(app.data().meals.playedCount==0&&d.card.position==0&&d.has(18,"Save failed"));
        d.failSave=false;app.key(Enter);assert(app.data().meals.playedCount==1);
        // Close a day (needs a date) so an archive exists, then browse it.
        app.key(Escape);app.key('8');app.key(Enter);assert(app.currentScreen()==Screen::Reward);app.key(Enter);
        app.key(Left);app.key(Tab);assert(app.currentScreen()==Screen::Home&&d.has("Archived day: read-only")); // LPS-115-CHG01: no Config from an archive
        app.key(Right);app.key(Left);app.key(' ');assert(app.currentScreen()==Screen::Home&&d.has("Archived day: read-only"));
        app.key(Right);app.key(' ');assert(app.currentScreen()==Screen::MealPlanner);
        Display broken;broken.exists=true;broken.stored.assign("{\"format\":\"lps-companion\"",false);
        App blocked(broken);blocked.start();blocked.key(' ');blocked.key(Enter);
        assert(blocked.data().meals.playedCount==0&&broken.has("writes blocked"));
    }
    // New day, new deck: closing the day deals 17 fresh cards; history is unchanged by the deck.
    {
        Display d;App app(d);app.start();app.key(' ');app.key(Enter);app.key(Right);app.key(Enter);
        assert(app.data().meals.playedCount==2);
        app.key(Escape);app.key('8');app.key(Enter);assert(app.currentScreen()==Screen::Reward);
        assert(app.data().meals.playedCount==0&&app.data().count==1);
        {State s;assert(d.stored.check(s)==SaveCheck::Valid&&s.meals.playedCount==0);}
        app.key(Enter);app.key(' ');assert(d.has(4,"17/17 left")&&d.card.card==0);
        // A failed close keeps today's deck.
        app.key(Enter);app.key(Escape);app.key('8');d.failSave=true;app.key(Enter);
        assert(app.data().meals.playedCount==1);d.failSave=false;
    }
    // Drawing: a coloured card with its sprite; played cards entirely grey; nothing outside the card.
    {
        Frame live;drawMealCard(live,MealCardView{11,0,Language::English});
        Frame played;drawMealCard(played,MealCardView{11,3,Language::English});
        Frame fr;drawMealCard(fr,MealCardView{4,0,Language::French});
        assert(live.labels==(std::vector<std::string>{"Food","Apple","1 medium"}));
        char cells[32];displayText("Thé à la menthe",cells,sizeof cells);
        assert(fr.labels[0]=="Boissons"&&fr.labels[1]==cells);
        for(int y=0;y<320;++y)for(int x=0;x<320;++x){
            const bool inside=x>=MealCardX&&x<MealCardX+MealCardW&&y>=MealCardY&&y<MealCardY+MealCardH;
            if(!inside)assert(live.at(x,y)==Frame::Unset&&played.at(x,y)==Frame::Unset);
            else if(played.at(x,y)!=Frame::Unset)assert(grey(played.at(x,y)));
        }
        assert(live.at(MealCardX,MealCardY)==Frame::Unset); // rounded corner
        assert(live.at(MealCardX+1,MealCardY+MealCardH/2)==meal_sprites::Border[meal_sprites::Apple]);
        assert(fr.at(MealCardX+1,MealCardY+MealCardH/2)==meal_sprites::Border[meal_sprites::MintTea]);
        assert(live.at(MealCardX+6,MealCardY+MealCardH-12)==MealCardBody);
        // The apple sprite brings red into the card centre; the played one is grey.
        unsigned red=0;for(int y=MealCardY+24;y<MealCardY+152;++y)for(int x=MealCardX+8;x<MealCardX+184;++x){const uint32_t p=live.at(x,y);if((p>>16)>180&&((p>>8)&255)<120&&(p&255)<120)++red;}
        assert(red>1000);
        assert(played.at(MealCardX+1,MealCardY+MealCardH/2)==mealGrey(meal_sprites::Border[meal_sprites::Apple]));
        // The portion sits on the card's ribbon colour; the Blank card has no name or portion below its art.
        assert(live.at(MealCardX+MealCardW/2-38,MealCardY+178)==meal_sprites::Ribbon[meal_sprites::Apple]);
        Frame blank;drawMealCard(blank,MealCardView{14,0,Language::French});
        assert(blank.labels==std::vector<std::string>{"Extra"}&&blank.at(MealCardX+1,MealCardY+MealCardH/2)==meal_sprites::Border[meal_sprites::Blank]);
        // Sprites are 4 bits per pixel in flash: 2816 bytes each.
        static_assert(sizeof meal_sprites::Pixels==meal_sprites::Count*88*64/2,"4bpp 88x64");
    }
    // LPS-114-CHG02: CSV file name, content in order of play, quoting.
    {
        char name[16];
        mealCsvName(Date{2026,11,14},name,sizeof name);assert(!std::strcmp(name,"MP261114.CSV"));
        mealCsvName(Date{2000,1,5},name,sizeof name);assert(!std::strcmp(name,"MP000105.CSV"));
        mealCsvName(Date{2099,12,31},name,sizeof name);assert(!std::strcmp(name,"MP991231.CSV"));
        MealDeckState m;assert(mealCsv(m)=="order,category,card,portion\r\n");
        for(unsigned c:{4u,0u,14u,7u,2u})toggleMealCard(m,c);
        assert(mealCsv(m)=="order,category,card,portion\r\n1,Drinks,Mint Tea,1 cup\r\n2,Drinks,Coffee (Latte),1 mug\r\n3,Blank,Blank,\r\n4,Food,Light Cheese Wrap,1 wrap\r\n5,Drinks,Coffee (Black),1 cup\r\n");
        toggleMealCard(m,0);toggleMealCard(m,0);
        assert(mealCsv(m)=="order,category,card,portion\r\n1,Drinks,Mint Tea,1 cup\r\n2,Blank,Blank,\r\n3,Food,Light Cheese Wrap,1 wrap\r\n4,Drinks,Coffee (Black),1 cup\r\n5,Drinks,Coffee (Latte),1 mug\r\n");
        // First 16 cards, in the picocalc_meals_all.jsn order, stay the same; the
        // 17th line is n,Blank,Blank, when the third Extra is played.
        MealDeckState all;
        for(unsigned c:{15u,4u,11u,7u,2u,13u,9u,1u,14u,5u,10u,3u,8u,12u,6u,0u})toggleMealCard(all,c);
        const char* csv16=
            "order,category,card,portion\r\n"
            "1,Blank,Blank,\r\n"
            "2,Drinks,Mint Tea,1 cup\r\n"
            "3,Food,Apple,1 medium\r\n"
            "4,Food,Light Cheese Wrap,1 wrap\r\n"
            "5,Drinks,Coffee (Black),1 cup\r\n"
            "6,Food,Soup,1 bowl\r\n"
            "7,Food,Biscuit,1 serving\r\n"
            "8,Drinks,Coffee (Black),1 cup\r\n"
            "9,Blank,Blank,\r\n"
            "10,Drinks,Light Juice,1 glass\r\n"
            "11,Food,Cheese,1 portion\r\n"
            "12,Drinks,Tea,1 cup\r\n"
            "13,Food,Tomato Salad,1 bowl\r\n"
            "14,Food,Orange,1 medium\r\n"
            "15,Food,Light Cheese Wrap,1 wrap\r\n"
            "16,Drinks,Coffee (Latte),1 mug\r\n";
        assert(mealCsv(all)==csv16&&mealCsv(all).size()==448);
        toggleMealCard(all,16);
        assert(mealCsv(all)==std::string(csv16)+"17,Blank,Blank,\r\n"&&mealCsv(all).size()==465);
        auto field=[](const char* v){StringSink s;assert(writeCsvField(s,v));return s.text;};

        assert(field("Coffee (Latte)")=="Coffee (Latte)"&&field("")=="");
        assert(field("a,b")=="\"a,b\""&&field("say \"hi\"")=="\"say \"\"hi\"\"\""&&field("two\nlines")=="\"two\nlines\"");
        assert(field("Thé à la menthe")=="Thé à la menthe"); // UTF-8 passes through
        StringSink broken;broken.fail=true;assert(!writeMealCsv(m,broken));
    }
    // Leaving the planner (Space or Esc) exports the live day's deck; entering does not.
    {
        Display d;App app(d);app.start();
        app.key(' ');assert(d.mealExports==0);
        app.key(Enter);app.key(Right);app.key(Right);app.key(Enter);app.key(' ');
        assert(d.mealExports==1&&d.mealDate.year==2026&&d.mealDate.month==9&&d.mealDate.day==17);
        assert(d.mealDeck.playedCount==2&&d.mealDeck.order[0]==0&&d.mealDeck.order[1]==2);
        assert(!d.has(18,"Meal CSV export failed"));
        app.key(' ');app.key(Escape);assert(d.mealExports==2&&d.mealDeck.playedCount==2);
        // Nothing played still calls the adapter (it resets an existing file, or writes nothing).
        app.key(' ');app.key(Left);app.key(Enter);app.key(Right);app.key(Right);app.key(Enter);app.key(Escape);
        assert(d.mealExports==3&&d.mealDeck.playedCount==0);
        // A failed export is reported on Home; the deck stays saved; the next exit retries.
        app.key(' ');app.key(Enter);d.failMealCsv=true;app.key(Escape);
        assert(app.currentScreen()==Screen::Home&&d.has(18,"Meal CSV export failed")&&app.data().meals.playedCount==1);
        {State s;assert(d.stored.check(s)==SaveCheck::Valid&&s.meals.playedCount==1);}
        d.failMealCsv=false;app.key(' ');app.key(' ');assert(d.mealExports==5&&!d.has(18,"Meal CSV export failed"));
        // French message; closing the day exports nothing by itself.
        choose(app,Language::French);app.key(' ');d.failMealCsv=true;app.key(' ');assert(d.has(18,"Export CSV repas échoué"));
        d.failMealCsv=false;const unsigned before=d.mealExports;app.key('8');app.key(Enter);assert(d.mealExports==before);
        // Missing SD card: no export attempt (the red warning already shows).
        Display none;
        struct NoSd final:Platform{Display& d;explicit NoSd(Display& x):d(x){}
            void clear()override{d.clear();}void text(int x,int y,const char* t,bool r)override{d.text(x,y,t,r);}
            void alert(int x,int y,const char* t)override{d.alert(x,y,t);}void present()override{}void setPalette(Palette)override{}
            void mealCard(const MealCardView& v)override{d.mealCard(v);}
            LoadResult load(State&)override{return LoadResult::NoStorage;}bool save(const State&)override{return false;}
            bool exportIcs(const Day&,uint32_t,uint32_t,Language,const State&)override{return false;}
            bool exportWeightCsv(const Day&)override{return false;}
            bool exportMealCsv(const Date& a,const MealDeckState& b)override{return d.exportMealCsv(a,b);}};
        NoSd sd(none);App missing(sd);missing.start();missing.key(' ');missing.key(Escape);assert(none.mealExports==0);
    }
    // LPSC117-FEAT02-CHG03: interop with DOS v1.17 host fixtures, and v1.16 saves.
    {
        auto slurp=[](const char* path){
            std::FILE* f=std::fopen(path,"rb");assert(f);
            std::fseek(f,0,SEEK_END);const long n=std::ftell(f);assert(n>0);std::rewind(f);
            std::string s(std::size_t(n),'\0');
            assert(std::fread(s.data(),1,std::size_t(n),f)==std::size_t(n));std::fclose(f);return s;
        };
        auto writeGen=[](const State& s,uint32_t generation){
            std::array<char,lps_test::MemoryCapacity> bytes{};std::size_t n=0;
            lps_test::MemorySink sink(bytes,n);uint32_t crc=0;
            assert(writeSave(s,generation,sink,crc));
            return std::string(bytes.data(),n);
        };
        auto parseInfo=[](const std::string& t,State& out,SaveInfo& info){
            lps_test::MemorySource source(t.data(),t.size());
            return readSave(source,out,info);
        };
        // A v1.16 save (16 cards in played, no index 16) loads with the third
        // Extra present and unplayed; rewriting it is byte-identical. A v1.17
        // save that does not play card 16 is therefore identical to v1.16.
        const std::string all16=slurp("tests/fixtures/picocalc_meals_all.jsn");
        State s16;SaveInfo i16;
        assert(parseInfo(all16,s16,i16)==SaveCheck::Valid);
        assert(s16.meals.playedCount==16&&mealPlayPosition(s16.meals,16)==0&&mealFirstUnplayed(s16.meals,MealRow::Blank)==16);
        assert(writeGen(s16,i16.generation)==all16);
        assert(mealCsv(s16.meals)==slurp("tests/fixtures/mealcsv/MP261115.CSV"));
        const std::string some=slurp("tests/fixtures/picocalc_meals.jsn");
        State s5;SaveInfo i5;
        assert(parseInfo(some,s5,i5)==SaveCheck::Valid);
        assert(s5.meals.playedCount==5&&mealPlayPosition(s5.meals,16)==0);
        assert(writeGen(s5,i5.generation)==some);
        // The same v1.15 PicoCalc custom save already covered in json_save_test
        // also keeps the third Extra unplayed and rewrites identically.
        const std::string v115=slurp("tests/fixtures/picocalc_v115_custom.jsn");
        State s115;SaveInfo i115;
        assert(parseInfo(v115,s115,i115)==SaveCheck::Valid);
        assert(mealPlayPosition(s115.meals,16)==0&&writeGen(s115,i115.generation)==v115);
        // DOS v1.17 host write of picocalc_meals.jsn + card 16: load and rewrite
        // are byte-identical (PicoCalc <- DOS). played:[...,16] is accepted.
        const std::string dos=slurp("tests/fixtures/dos_v117_extra16.jsn");
        assert(dos.find("\"played\":[3,2,9,14,13,16]}")!=std::string::npos);
        State sdos;SaveInfo idos;
        assert(parseInfo(dos,sdos,idos)==SaveCheck::Valid);
        assert(sdos.meals.playedCount==6&&mealPlayPosition(sdos.meals,16)==6);
        const std::string dosout=writeGen(sdos,idos.generation);
        assert(dosout==dos);
        // The other direction: PicoCalc plays card 16 on the v1.16 meals save
        // and writes the same bytes the DOS v1.17 host wrote.
        toggleMealCard(s5.meals,16);
        assert(s5.meals.playedCount==6&&mealPlayPosition(s5.meals,16)==6);
        assert(writeGen(s5,i5.generation)==dos);
        toggleMealCard(s16.meals,16);
        assert(s16.meals.playedCount==17&&mealCsv(s16.meals)==slurp("tests/fixtures/mealcsv/MP261117.CSV"));
    }
    // Memory: the deck is 18 bytes (playedCount + 17 indices). LPSC117-FEAT02-CHG03.
    static_assert(sizeof(MealDeckState)==18,"compact deck state");
    assert(sizeof(State)==30332); // extra meals byte fills padding before hiddenHome
    std::printf("State: %zu bytes, MealDeckState: %zu bytes, sprites: %zu bytes\n",sizeof(State),sizeof(MealDeckState),sizeof meal_sprites::Pixels+sizeof meal_sprites::Palettes+sizeof meal_sprites::Border+sizeof meal_sprites::Ribbon);
    std::puts("PASS: Meal Planner: hidden SPACE entry/exit, home keys intact, row/card wrap, play/put back with order, greyed card, counter, FR labels, save/restore, v2 save without deck, CSV name/content/quoting and export on exit, invalid deck data, failed-save rollback, read-only archive, new deck at day close and card drawing.");
}
