#include <fstream>
#include <iomanip>
#include "spellChecker.h"

namespace college
{
    SpellChecker::SpellChecker(const char* filename)
    {
        std::ifstream file(filename);
        if (!file)
            throw "Bad file name!";

        for (int i = 0; i < 6 && file; ++i)
        {
            file >> m_badWords[i] >> m_goodWords[i];
            m_replacementCount[i] = 0;
        }
    }

    void SpellChecker::operator()(std::string& text)
    {
        for (int i = 0; i < 6; ++i)
        {
            size_t pos = 0;
            while ((pos = text.find(m_badWords[i], pos)) != std::string::npos)
            {
                text.replace(pos, m_badWords[i].length(), m_goodWords[i]);
                m_replacementCount[i]++;
                pos += m_goodWords[i].length();
            }
        }
    }

    void SpellChecker::showStatistics(std::ostream& out) const
    {
        out << "Spellchecker Statistics\n";
        for (int i = 0; i < 6; ++i)
        {
            out << std::left << std::setw(15) << m_badWords[i] << ": "
                << m_replacementCount[i] << " replacements\n";
        }
    }
}
