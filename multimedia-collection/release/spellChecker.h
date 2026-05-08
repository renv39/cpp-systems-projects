#ifndef COLLEGE_SPELLCHECKER_H
#define COLLEGE_SPELLCHECKER_H

#include <string>
#include <iostream>

namespace college
{
    class SpellChecker
    {
        std::string m_badWords[6]{};
        std::string m_goodWords[6]{};
        int m_replacementCount[6]{};

    public:
        SpellChecker(const char* filename);
        void operator()(std::string& text);
        void showStatistics(std::ostream& out) const;
    };
}

#endif
