#ifndef SG_STREAMFORMAT_H
#define SG_STREAMFORMAT_H

#include <ostream>

// Restore the caller's output formatting when leaving a writer.
class SgStreamFormat
{
public:
    explicit SgStreamFormat(std::ostream& out)
        : m_out(out), m_flags(out.flags()), m_precision(out.precision()),
          m_width(out.width()), m_fill(out.fill()) {}

    ~SgStreamFormat()
    {
        m_out.flags(m_flags);
        m_out.precision(m_precision);
        m_out.width(m_width);
        m_out.fill(m_fill);
    }

private:
    std::ostream& m_out;
    std::ios_base::fmtflags m_flags;
    std::streamsize m_precision;
    std::streamsize m_width;
    char m_fill;
};

#endif
