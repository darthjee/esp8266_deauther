# frozen_string_literal: true

lib = File.expand_path('../source', __dir__)
$LOAD_PATH.unshift(lib) unless $LOAD_PATH.include?(lib)

require 'simplecov'
require 'simplecov-lcov'
require_relative 'support/absolute_lcov_formatter'

AbsoluteLcovFormatter.config do |config|
  config.report_with_single_file = true
  config.single_report_path = 'coverage/lcov.info'
end

SimpleCov.formatter = SimpleCov::Formatter::MultiFormatter.new(
  [
    SimpleCov::Formatter::HTMLFormatter,
    AbsoluteLcovFormatter
  ]
)
SimpleCov.start do
  track_files '**/*.rb'
  add_filter %r{^/spec/}
  add_filter '/fonts/random/generate.rb'
end

require 'securerandom'
require 'pry-nav'
require 'factory_bot'
require 'font_helper'

Dir[File.expand_path('spec/support/**/*.rb')].each { |f| require f }

RSpec.configure do |config|
  config.expect_with :rspec do |expectations|
    expectations.include_chain_clauses_in_custom_matcher_descriptions = true
  end

  config.shared_context_metadata_behavior = :apply_to_host_groups

  config.filter_run_when_matching :focus
end

RSpec::Matchers.define_negated_matcher :not_raise_error, :raise_error
RSpec::Matchers.define_negated_matcher :not_change, :change
