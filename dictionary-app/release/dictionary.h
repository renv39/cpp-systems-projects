#ifndef COLLEGE_DICTIONARY_H
#define COLLEGE_DICTIONARY_H
#include <string>
#include <iostream>

namespace college {
    enum class PartOfSpeech {
        Unknown,
        Noun,
        Pronoun,
        Adjective,
        Adverb,
        Verb,
        Preposition,
        Conjunction,
        Interjection,
    };

    std::ostream &operator<<(std::ostream &os, PartOfSpeech p);

    struct Word {
        std::string m_word{};
        std::string m_definition{};
        PartOfSpeech m_pos = PartOfSpeech::Unknown;
    };

    class Dictionary {
        Word *words{};
        size_t size{};

    public:
        Dictionary();
        ~Dictionary();
        Dictionary(const Dictionary &src);
        Dictionary &operator=(const Dictionary &src);
        Dictionary(Dictionary &&src) noexcept;
        Dictionary &operator=(Dictionary &&src) noexcept;
        Dictionary(const char *filename);
        void searchWord(const char *word);
    };
}


#endif //COLLEGE_DICTIONARY_H
