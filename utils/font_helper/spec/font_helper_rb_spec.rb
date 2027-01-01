# frozen_string_literal: true

require 'spec_helper'
require 'open3'
require 'rbconfig'
require 'tmpdir'

describe 'font_helper.rb' do # rubocop:disable RSpec/DescribeClass
  subject(:result) { Open3.capture3(RbConfig.ruby, script, *arguments) }

  let(:script)      { File.expand_path('../font_helper.rb', __dir__) }
  let(:directory)   { Dir.mktmpdir }
  let(:script_path) { File.join(directory, 'script.yml') }
  let(:output_path) { File.join(directory, 'output.txt') }
  let(:font_path)   { File.expand_path('support/fixtures/font.txt', __dir__) }
  let(:stdout)      { result[0] }
  let(:stderr)      { result[1] }
  let(:exit_code)   { result[2].exitstatus }
  let(:usage)       { "Usage: ruby font_helper.rb script <path>\n" }

  before do
    File.write(script_path, <<~YAML)
      - command: Open
        arguments: ['#{font_path}']
      - command: Write
        arguments: ['#{output_path}']
    YAML
  end

  after { FileUtils.remove_entry(directory) }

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

  context 'with a script' do
    let(:arguments) { ['script', script_path] }

    it 'succeeds' do
      expect(exit_code).to eq(0)
    end

    it 'writes the font' do
      result

      expect(File).to exist(output_path)
    end
  end

  describe 'loaded in process' do
    before { stub_const('ARGV', arguments) }

    context 'with a script' do
      let(:arguments) { ['script', script_path] }

      it 'runs the script, writing the font' do
        expect { load script }
          .to change { File.exist?(output_path) }.from(false).to(true)
      end
    end

    context 'without arguments' do
      let(:arguments) { [] }

      it 'prints the usage to stderr and fails' do
        expect { load script }
          .to output(usage).to_stderr
          .and raise_error(an_instance_of(SystemExit).and(having_attributes(status: 1)))
      end
    end
  end
end
