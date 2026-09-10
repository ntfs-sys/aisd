import std;

bool palindrome(const char *string)
{
    const char *end = string;
    while (*end)
    {
        end++;
    }
    --end;
    while (string < end)
    {
        if (*string != *end)
        {
            return false;
        }
        string++;
        end--;
    }
    return true;
}

bool is_repeat(const char* str){
    const char* point = str;
    for(;*point;point++){
        for(const char* i = point + 1; *i != 0;i++)
        {
            if (*i==*point)
            {
                return 1;
            }
        }
    }
    return 0;
}

int main()
{
    const char string[] = "shalahs";

    bool res = is_repeat(string);
    std::println("{}, {}",palindrome(string), res);
    return 0;
}