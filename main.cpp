#include <iostream>
#include <cstdlib>
#include <ctime>

using namespace std;

enum enOperationType{ add =1 , sub =2 , mul =3 , dev =4 , mix =5};
enum enQuestionsLevel {EasyLevel =1 , MedLevel =2 , HardLevel =3 , MixLevel =4};
struct stQuestion{
  int denominator , numerator ;
  enOperationType OperationType ;
  enQuestionsLevel QuestionLevel ;
  int CorrectAnswer = 0 , PlayerAnswer = 0 ;
  bool AnswerResult = false ;
};

struct stQuizz{
  stQuestion QuestionList[100] ;
  short NumberOfQuestions ;
  enOperationType OperationType ;
  enQuestionsLevel QuestionLevel ;
  short NumberOfWrongAnswers = 0 , NumberOfRightAnswers = 0 ;
  bool isPass ;
} ;


short ReadNumberofQuestion(){
  short NumberQuestion ;

  do{
    cout << "Add the number of questions you want to test." << endl ;
    cin >> NumberQuestion ;
  }while(NumberQuestion < 1 || NumberQuestion > 50);

  return NumberQuestion ;
}
enQuestionsLevel ReadQuestionsLevel(){
  short Level ;

  do{
    cout << "Choose exam difficulty : [1: EasyLevel] [2: MedLevel] [3: HardLevel] [4: MixLevel] " << endl ;
    cin >> Level ;
  }while(Level < 1 || Level > 4);

  return (enQuestionsLevel)Level ;
}
enOperationType ReadOperationType(){
  short Operator ;
  do{
    cout << "Choose exam Operator : [1: Add] [2: Sub] [3: Mul] [4: Dev] [5: Mix] " << endl;
    cin >> Operator ;
  }while(Operator < 1 || Operator > 5);
  return (enOperationType)Operator ;
}

short RandomNumber(short From , short To){
   //Function to generate a random number

   short Random = rand() % (To - From) + From ;
   return Random ;
}

short SumpleCalcul(short Denominator , short Numerator , enOperationType Opetator){
   switch(Opetator){
     case enOperationType::add :
       return Denominator + Numerator ;

     case enOperationType::sub :
       return Denominator - Numerator ;

     case enOperationType::mul :
       return Denominator * Numerator ;

     case enOperationType::dev :
       return Denominator / Numerator ;
     }
}

enQuestionsLevel GenerateMixLevel(enQuestionsLevel Level){
   if(Level == enQuestionsLevel::MixLevel){
      return (enQuestionsLevel)RandomNumber(1 , 3) ;
 }
}
enOperationType GenerateMixOpr(enOperationType Operator){
  if(Operator == enOperationType::mix){
      return (enOperationType)RandomNumber(1 , 4) ;
  }
}

//Create a single question data for the exam
stQuestion GenerateQuestion(enQuestionsLevel LevelQuestion , enOperationType Operator){
     stQuestion Question ;

     LevelQuestion = GenerateMixLevel(LevelQuestion);
     Operator = GenerateMixOpr(Operator);

     Question.OperationType = Operator ;

     switch(LevelQuestion){
       case enQuestionsLevel::EasyLevel :
         Question.denominator = RandomNumber(1 , 50) ;
         Question.numerator = RandomNumber(1 , 50) ;

         Question.CorrectAnswer = SumpleCalcul(Question.denominator , Question.numerator , Operator);
         break ;

       case enQuestionsLevel::MedLevel :
         Question.denominator = RandomNumber(50 , 100) ;
         Question.numerator = RandomNumber(50 , 100) ;

         Question.CorrectAnswer = SumpleCalcul(Question.denominator , Question.numerator , Operator);
         break ;

       case enQuestionsLevel::HardLevel :
         Question.denominator = RandomNumber(100 , 1000) ;
         Question.numerator = RandomNumber(100 , 1000) ;

         Question.CorrectAnswer = SumpleCalcul(Question.denominator , Question.numerator , Operator);
         break ;

     }
     return Question ;
}

//Create a number of exam questions
void GenerateQuizzQuestions(stQuizz &Quizz){

   for(short index = 0 ; index < Quizz.NumberOfQuestions ; index++){
    Quizz.QuestionList[index] = GenerateQuestion(Quizz.QuestionLevel , Quizz.OperationType);
   }
}

string OperatorCalculationsText(enOperationType Operator){
  string arrQuestionOperator[4] = { "+" , "-" , "*" , "/"} ;
  return  arrQuestionOperator[Operator - 1] ;
}

string GetOperatorSymbol(enOperationType Operator){
  string arrQuestionOperator[5] = { "+" , "-" , "*" , "/" , "Mix" } ;
  return  arrQuestionOperator[Operator - 1] ;
}

string GetLevelText(enQuestionsLevel Level){
  string arrQuestionLevel[4] = { "Easy" , "Med" , "Hard" , "Mix"} ;
  return  arrQuestionLevel[Level - 1] ;
}

void PrintQuestion(stQuizz Quizz , short QuestoinNumber){
     cout << "Question ["<< QuestoinNumber + 1 << "|" << Quizz.NumberOfQuestions << "]" << endl ;
     cout << Quizz.QuestionList[QuestoinNumber].denominator << endl ;
     cout << Quizz.QuestionList[QuestoinNumber].numerator << endl;
     cout << "______ " << OperatorCalculationsText(Quizz.QuestionList[QuestoinNumber].OperationType) << endl ;
}

short ReadQuestionsAnswar(){
   short PlayerAnswer ;
   cin >> PlayerAnswer ;
   return PlayerAnswer;
}

void SetRusltAnswerQuestioncreenColor(bool AnswerResul){

  if(AnswerResul == true){
       system("color 4c") ;
  }
  system("color 9c") ;
}

//Beginning of exam questions
string CorrectTheAnswer(stQuizz &Quizz , short QuestoinNumber){
   if(Quizz.QuestionList[QuestoinNumber].CorrectAnswer == Quizz.QuestionList[QuestoinNumber].PlayerAnswer){
       cout << "The answer is correct (:" << endl ;
       Quizz.QuestionList[QuestoinNumber].AnswerResult = true ;
       Quizz.NumberOfRightAnswers++ ;
   }else{
      cout << "The answer is wrong ):" << endl ;
      cout << "correct answer is : " << Quizz.QuestionList[QuestoinNumber].CorrectAnswer ;
      Quizz.QuestionList[QuestoinNumber].AnswerResult = false ;
      Quizz.NumberOfWrongAnswers++ ;
   }

   SetRusltAnswerQuestioncreenColor(Quizz.QuestionList[QuestoinNumber].AnswerResult);
   cout << endl ;
}

void AskAndCorrectQuestionListAnswers(stQuizz &Quizz){
   for(short index = 0 ; index < Quizz.NumberOfQuestions ; index++){
      PrintQuestion(Quizz , index);
      Quizz.QuestionList[index].PlayerAnswer = ReadQuestionsAnswar();
      CorrectTheAnswer(Quizz , index) ;
   }

   // Part End of exam
   Quizz.isPass = (Quizz.NumberOfRightAnswers >= Quizz.NumberOfWrongAnswers) ;
}

string GetFinalRusltText(bool FinalRuslt){
  if(FinalRuslt == true){
    return "Pass";
  }else{
    return "Fail";
  }
}

void EndGameScoreData(stQuizz Quizz){
    cout << "______________________\n\n";
    cout << "Final Ruslts is " << GetFinalRusltText(Quizz.isPass) ;
    cout << "______________________\n\n" << endl ;
    cout << "Number Of Question : " << Quizz.NumberOfQuestions << endl ;
    cout << "Question Level : " << GetLevelText(Quizz.QuestionLevel) << endl ;
    cout << "Operator : " << GetOperatorSymbol(Quizz.OperationType) << endl ;
    cout << "Number Of Right Answers : " << Quizz.NumberOfRightAnswers << endl ;
    cout << "Number Of Wrong Answers : " << Quizz.NumberOfWrongAnswers << endl ;
    cout << "__________________________" << endl ;
}

void PlayGame(){
   stQuizz Quizz ;

   Quizz.NumberOfQuestions = ReadNumberofQuestion();
   Quizz.QuestionLevel = ReadQuestionsLevel();
   Quizz.OperationType = ReadOperationType();

   GenerateQuizzQuestions(Quizz) ;
   AskAndCorrectQuestionListAnswers(Quizz) ;
   EndGameScoreData(Quizz);
}
void ResetScreen(){
   system("cls");
   system("color 0F");
}

void StarGame(){
   char PlayAgain ;

   do{
       ResetScreen();
       PlayGame() ;
       cout << "Do You Want To Play  Again ['Y' or 'y']" << endl ;
       cin >> PlayAgain ;
   }while(PlayAgain == 'Y' || PlayAgain == 'y') ;
}
int main()
{
    StarGame();
    return 0;
}
