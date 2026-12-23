# frozen_string_literal: true

require 'open3'
require 'rbconfig'

describe 'font_helper.rb' do # rubocop:disable RSpec/DescribeClass
  subject(:result) { Open3.capture3(RbConfig.ruby, script, *arguments) }

  let(:script)    { File.expand_path('../font_helper.rb', __dir__) }
  let(:stdout)    { result[0] }
  let(:stderr)    { result[1] }
  let(:exit_code) { result[2].exitstatus }
  let(:usage)     { "Usage: ruby font_helper.rb script <path>\n" }

  shared_examples 'a rejected call' do
    # stderr may start with gem deprecation warnings, so only its end is checked
    it 'prints the usage to stderr and fails' do
      expect([stdout, stderr, exit_code]).to match(['', end_with(usage), 1])
    end
  end

  context 'without arguments' do
    let(:arguments) { [] }

    it_behaves_like 'a rejected call'
  end

  context 'with an unknown command' do
    let(:arguments) { %w[read foo] }

    it_behaves_like 'a rejected call'
  end
end
