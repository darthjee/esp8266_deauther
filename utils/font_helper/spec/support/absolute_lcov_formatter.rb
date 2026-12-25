# frozen_string_literal: true

# LCOV formatter writing absolute SF: paths.
#
# The gem writes them relative to SimpleCov.root (utils/font_helper), while
# CI expects absolute paths, from which it strips the checkout root.
class AbsoluteLcovFormatter < SimpleCov::Formatter::LcovFormatter
  private

  def format_file(file)
    super.sub(%r{\ASF:\./}, "SF:#{SimpleCov.root}/")
  end
end
