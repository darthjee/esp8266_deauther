# frozen_string_literal: true

require 'open3'
require 'tmpdir'

describe 'font_helper.sh' do # rubocop:disable RSpec/DescribeClass
  subject(:result) { Open3.capture3(env, script, *arguments) }

  let(:script)    { File.expand_path('../font_helper.sh', __dir__) }
  let(:stdout)    { result[0] }
  let(:stderr)    { result[1] }
  let(:exit_code) { result[2].exitstatus }

  let(:stub_dir)  { Dir.mktmpdir }
  let(:calls)     { File.join(stub_dir, 'calls') }
  let(:stub_code) { 0 }
  let(:env)       { { 'PATH' => "#{stub_dir}:#{ENV.fetch('PATH')}" } }

  let(:docker_arguments) { File.readlines(calls, chomp: true) }

  let(:usage) do
    <<~USAGE
      Helper to generate font arrays

      Usage: #{script} <command>

      Commands:
        dev            Open a shell inside the container
        script <path>  Run a font script, such as fonts/<name>/script.yml
        help           Show this help
    USAGE
  end

  before do
    stub = File.join(stub_dir, 'docker-compose')

    File.write(stub, <<~BASH)
      #!/bin/bash
      printf '%s\\n' "$@" > '#{calls}'
      exit #{stub_code}
    BASH
    File.chmod(0o755, stub)
  end

  after { FileUtils.remove_entry(stub_dir) }

  shared_examples 'a help call' do
    it 'prints the usage to stdout' do
      expect([stdout, stderr, exit_code]).to eq([usage, '', 0])
    end

    it 'does not call docker-compose' do
      result

      expect(File).not_to exist(calls)
    end
  end

  shared_examples 'a rejected call' do |message|
    it 'prints the error and usage to stderr and fails' do
      expect([stdout, stderr, exit_code]).to eq(['', "#{message}\n#{usage}", 1])
    end

    it 'does not call docker-compose' do
      result

      expect(File).not_to exist(calls)
    end
  end

  context 'without arguments' do
    let(:arguments) { [] }

    it_behaves_like 'a help call'
  end

  context 'with help' do
    let(:arguments) { ['help'] }

    it_behaves_like 'a help call'
  end

  context 'with an unknown command' do
    let(:arguments) { %w[read foo] }

    it_behaves_like 'a rejected call', 'Unknown command: read'
  end

  context 'with script and no path' do
    let(:arguments) { ['script'] }

    it_behaves_like 'a rejected call', 'Missing script path'
  end

  context 'with dev' do
    let(:arguments) { ['dev'] }

    it 'opens a shell in the container' do
      result

      expect(docker_arguments).to eq(%w[run font_helper /bin/bash])
    end
  end

  context 'with a script path containing spaces' do
    let(:arguments) { ['script', 'fonts/my font/script.yml'] }

    it 'passes the path as a single argument' do
      result

      expect(docker_arguments)
        .to eq(['run', 'font_helper', 'ruby', 'font_helper.rb', 'script', 'fonts/my font/script.yml'])
    end

    it 'succeeds' do
      expect(exit_code).to eq(0)
    end
  end

  context 'when the script run fails' do
    let(:arguments) { ['script', 'fonts/foo/script.yml'] }
    let(:stub_code) { 3 }

    it 'keeps the exit code' do
      expect(exit_code).to eq(3)
    end
  end
end
