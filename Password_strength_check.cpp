#include<iostream>
#include<string>
#include<ctime>
#include<cstdlib>
using namespace std;

//Custom exception class for handling invalid inputs
class InvalidInputException
{
    private:
    string message;
    
    public:
    //Constructor to set error message
    InvalidInputException(string message)
    {
        this->message = message;
    }
    
    //Display the exception message
    void showException()
    {
        cout<<"Error: "<<message<<endl;
    }
};

//Base class for password operations
class Password
{
    protected:
    string generatedPassword;
    int length;
    
    public:
    //Default constructor
    Password():generatedPassword(""),length(0)
    {}
    
    //Parameterized constructor - fixed initialization order
    Password(int length):generatedPassword(""),length(length)
    {}
    
    //Virtual destructor - important for proper cleanup
    virtual ~Password()
    {}
    
    //Setter methods
    void setLength(int length)
    {
        this->length = length;
    }
    
    void setGeneratedPassword(string generatedPassword)
    {
        this->generatedPassword = generatedPassword;
    }
    
    //Getter methods
    int getLength()
    {
        return this->length;
    }
    
    string getGeneratedPassword()
    {
        return this->generatedPassword;
    }
    
    //Pure virtual function for generating password
    virtual void generatePassword() = 0;
    
    //Display password
    virtual void display() = 0;
};

//Password generator class - inherits from Password base class
class PasswordGenerator:public Password
{
    private:
    bool useLowercase;
    bool useUppercase;
    bool useDigits;
    bool useSpecial;
    
    //Character sets for password generation
    string lowercase;
    string uppercase;
    string digits;
    string special;
    
    public:
    //Default constructor - all character types enabled by default - fixed initialization order
    PasswordGenerator():Password(),useLowercase(true),useUppercase(true),useDigits(true),useSpecial(true),
                        lowercase("abcdefghijklmnopqrstuvwxyz"),
                        uppercase("ABCDEFGHIJKLMNOPQRSTUVWXYZ"),
                        digits("0123456789"),
                        special("!@#$%^&*()_+-=[]{}|;:,.<>?")
    {}
    
    //Parameterized constructor - fixed initialization order
    PasswordGenerator(int length, bool useLowercase, bool useUppercase, bool useDigits, bool useSpecial):
        Password(length),useLowercase(useLowercase),useUppercase(useUppercase),useDigits(useDigits),useSpecial(useSpecial),
        lowercase("abcdefghijklmnopqrstuvwxyz"),
        uppercase("ABCDEFGHIJKLMNOPQRSTUVWXYZ"),
        digits("0123456789"),
        special("!@#$%^&*()_+-=[]{}|;:,.<>?")
    {}
    
    //Accept user preferences for password generation
    void acceptData()
    {
        char choice;
        
        //Get password length from user
        cout<<"Enter password length (minimum 8): ";
        cin>>length;
        
        //Validate password length
        try
        {
            if(length < 8 or length > 128)
            {
                throw InvalidInputException("Password length must be between 8 and 128!");
            }
        }
        catch(InvalidInputException e)
        {
            e.showException();
            length = 12; //Set default length if invalid
            cout<<"Using default length: 12"<<endl;
        }
        
        //Get character type preferences
        cout<<"Include lowercase letters (a-z)? (y/n): ";
        cin>>choice;
        useLowercase = (choice == 'y' || choice == 'Y');
        
        cout<<"Include uppercase letters (A-Z)? (y/n): ";
        cin>>choice;
        useUppercase = (choice == 'y' || choice == 'Y');
        
        cout<<"Include digits (0-9)? (y/n): ";
        cin>>choice;
        useDigits = (choice == 'y' || choice == 'Y');
        
        cout<<"Include special characters (!@#$...)? (y/n): ";
        cin>>choice;
        useSpecial = (choice == 'y' || choice == 'Y');
        
        //Validate at least one character type is selected
        try
        {
            if(!useLowercase and !useUppercase and !useDigits and !useSpecial)
            {
                throw InvalidInputException("At least one character type must be selected!");
            }
        }
        catch(InvalidInputException e)
        {
            e.showException();
            //Enable all by default
            useLowercase = true;
            useUppercase = true;
            useDigits = true;
            useSpecial = true;
            cout<<"Using all character types by default."<<endl;
        }
    }
    
    //Generate random password based on user preferences
    void generatePassword()
    {
        string characterPool = ""; //Pool of characters to use
        
        //Build character pool based on user choices
        if(useLowercase)
        {
            characterPool += lowercase;
        }
        if(useUppercase)
        {
            characterPool += uppercase;
        }
        if(useDigits)
        {
            characterPool += digits;
        }
        if(useSpecial)
        {
            characterPool += special;
        }
        
        //Clear any previous password
        generatedPassword = "";
        
        //Seed random number generator
        srand(time(0));
        
        //Generate password by picking random characters
        for(int i = 0; i < length; i++)
        {
            int randomIndex = rand() % characterPool.length();
            generatedPassword += characterPool[randomIndex];
        }
    }
    
    //Calculate password strength
    string calculateStrength()
    {
        int score = 0;
        
        //Check length - longer is stronger
        if(length >= 8) score++;
        if(length >= 12) score++;
        if(length >= 16) score++;
        
        //Check for different character types
        bool hasLower = false;
        bool hasUpper = false;
        bool hasDigit = false;
        bool hasSpecial = false;
        
        //Scan through password to check character types - fixed comparison warning
        for(size_t i = 0; i < generatedPassword.length(); i++)
        {
            char c = generatedPassword[i];
            
            if(c >= 'a' and c <= 'z') hasLower = true;
            if(c >= 'A' and c <= 'Z') hasUpper = true;
            if(c >= '0' and c <= '9') hasDigit = true;
            if(special.find(c) != string::npos) hasSpecial = true;
        }
        
        //Add points for each character type present
        if(hasLower) score++;
        if(hasUpper) score++;
        if(hasDigit) score++;
        if(hasSpecial) score++;
        
        //Return strength level based on score
        if(score >= 7) return "Very Strong";
        if(score >= 5) return "Strong";
        if(score >= 3) return "Medium";
        return "Weak";
    }
    
    //Display generated password and its details
    void display()
    {
        cout<<endl;
        cout<<"___________________PASSWORD GENERATED___________________"<<endl;
        cout<<"Password: "<<generatedPassword<<endl;
        cout<<"Length: "<<generatedPassword.length()<<" characters"<<endl;
        cout<<"Strength: "<<calculateStrength()<<endl;
        
        //Show what character types are included
        cout<<"Character types used: ";
        if(useLowercase) cout<<"Lowercase ";
        if(useUppercase) cout<<"Uppercase ";
        if(useDigits) cout<<"Digits ";
        if(useSpecial) cout<<"Special ";
        cout<<endl;
        cout<<"________________________________________________________"<<endl;
    }
};

//Password strength checker class - inherits from Password base class
class PasswordStrengthChecker:public Password
{
    private:
    string passwordToCheck;
    
    public:
    //Default constructor - fixed initialization order
    PasswordStrengthChecker():Password(),passwordToCheck("")
    {}
    
    //Accept password from user to check its strength
    void acceptPasswordToCheck()
    {
        cout<<"Enter password to check strength: ";
        cin>>passwordToCheck;
        
        //Validate password is not empty
        try
        {
            if(passwordToCheck.empty())
            {
                throw InvalidInputException("Password cannot be empty!");
            }
        }
        catch(InvalidInputException e)
        {
            e.showException();
            return;
        }
        
        length = passwordToCheck.length();
    }
    
    //This function is required by base class but not used here
    void generatePassword()
    {
        //Not applicable for strength checker
    }
    
    //Analyze password and calculate its strength
    string analyzeStrength()
    {
        int score = 0;
        
        //Length scoring
        if(length >= 8) score++;
        if(length >= 12) score++;
        if(length >= 16) score++;
        
        //Character type checking
        bool hasLower = false;
        bool hasUpper = false;
        bool hasDigit = false;
        bool hasSpecial = false;
        
        //Scan password to check what character types it contains - fixed comparison warning
        for(size_t i = 0; i < passwordToCheck.length(); i++)
        {
            char c = passwordToCheck[i];
            
            if(c >= 'a' and c <= 'z') hasLower = true;
            if(c >= 'A' and c <= 'Z') hasUpper = true;
            if(c >= '0' and c <= '9') hasDigit = true;
            //Check if character is special (not alphanumeric)
            if(!((c >= 'a' and c <= 'z') or (c >= 'A' and c <= 'Z') or (c >= '0' and c <= '9')))
            {
                hasSpecial = true;
            }
        }
        
        //Add points for complexity
        if(hasLower) score++;
        if(hasUpper) score++;
        if(hasDigit) score++;
        if(hasSpecial) score++;
        
        //Return strength level
        if(score >= 7) return "Very Strong";
        if(score >= 5) return "Strong";
        if(score >= 3) return "Medium";
        return "Weak";
    }
    
    //Display password analysis results
    void display()
    {
        //Check character types present
        bool hasLower = false;
        bool hasUpper = false;
        bool hasDigit = false;
        bool hasSpecial = false;
        
        //Fixed comparison warning
        for(size_t i = 0; i < passwordToCheck.length(); i++)
        {
            char c = passwordToCheck[i];
            
            if(c >= 'a' and c <= 'z') hasLower = true;
            if(c >= 'A' and c <= 'Z') hasUpper = true;
            if(c >= '0' and c <= '9') hasDigit = true;
            if(!((c >= 'a' and c <= 'z') or (c >= 'A' and c <= 'Z') or (c >= '0' and c <= '9')))
            {
                hasSpecial = true;
            }
        }
        
        cout<<endl;
        cout<<"___________________PASSWORD ANALYSIS___________________"<<endl;
        cout<<"Password Length: "<<length<<" characters"<<endl;
        cout<<"Strength Level: "<<analyzeStrength()<<endl;
        cout<<endl;
        cout<<"Character Analysis:"<<endl;
        cout<<"Contains lowercase letters: "<<(hasLower ? "Yes" : "No")<<endl;
        cout<<"Contains uppercase letters: "<<(hasUpper ? "Yes" : "No")<<endl;
        cout<<"Contains digits: "<<(hasDigit ? "Yes" : "No")<<endl;
        cout<<"Contains special characters: "<<(hasSpecial ? "Yes" : "No")<<endl;
        cout<<endl;
        
        //Give recommendations for improving password
        cout<<"Recommendations:"<<endl;
        if(length < 12)
        {
            cout<<"- Use at least 12 characters for better security"<<endl;
        }
        if(!hasLower or !hasUpper or !hasDigit or !hasSpecial)
        {
            cout<<"- Include all character types (lowercase, uppercase, digits, special)"<<endl;
        }
        if(length >= 12 and hasLower and hasUpper and hasDigit and hasSpecial)
        {
            cout<<"- Great password! Keep it safe and don't share it."<<endl;
        }
        cout<<"________________________________________________________"<<endl;
    }
};

//Menu function for user interface
int menu()
{
    int choice;
    cout<<endl;
    cout<<"________________________________________________________"<<endl;
    cout<<"            PASSWORD GENERATOR & CHECKER"<<endl;
    cout<<"________________________________________________________"<<endl;
    cout<<"0. Exit"<<endl;
    cout<<"1. Generate New Password"<<endl;
    cout<<"2. Check Password Strength"<<endl;
    cout<<"Enter your choice: ";
    cin>>choice;
    cout<<"________________________________________________________"<<endl;
    return choice;
}

int main()
{
    Password *ptr; //Base class pointer for polymorphism
    int choice;
    
    cout<<"========================================================="<<endl;
    cout<<"        Welcome to Password Manager Tool"<<endl;
    cout<<"========================================================="<<endl;
    
    //Menu driven program
    while((choice = menu()) != 0)
    {
        switch(choice)
        {
            case 1: //Generate new password
            {
                ptr = new PasswordGenerator();
                
                //Cast to PasswordGenerator to access specific methods
                PasswordGenerator *genPtr = (PasswordGenerator*)ptr;
                genPtr->acceptData();
                genPtr->generatePassword();
                ptr->display();
                
                delete ptr; //Free memory - now safe with virtual destructor
                break;
            }
            
            case 2: //Check password strength
            {
                ptr = new PasswordStrengthChecker();
                
                //Cast to PasswordStrengthChecker to access specific methods
                PasswordStrengthChecker *checkPtr = (PasswordStrengthChecker*)ptr;
                checkPtr->acceptPasswordToCheck();
                ptr->display();
                
                delete ptr; //Free memory - now safe with virtual destructor
                break;
            }
            
            default: //Invalid choice
            {
                cout<<"Invalid choice! Please try again."<<endl;
                break;
            }
        }
    }
    
    cout<<endl;
    cout<<"Exiting Password Manager!"<<endl;
    
    return 0;
}
