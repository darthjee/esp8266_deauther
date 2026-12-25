# frozen_string_literal: true

require 'spec_helper'
require 'tmpdir'

describe AbsoluteLcovFormatter do
  subject(:formatter) { described_class.new }

  let(:directory)   { Dir.mktmpdir }
  let(:report_path) { File.join(directory, 'lcov.info') }
  let(:source_path) { File.join(SimpleCov.root, 'source/array_ext.rb') }
  let(:source_file) do
    SimpleCov::SourceFile.new(source_path, { 'lines' => [1, 0, nil] })
  end
  let(:result) do
    instance_double(
      SimpleCov::Result, files: [source_file], command_name: 'RSpec'
    )
  end

  before do
    allow(described_class.config)
      .to receive_messages(
        report_with_single_file?: true, single_report_path: report_path
      )
    allow($stdout).to receive(:puts)
  end

  after { FileUtils.remove_entry(directory) }

  describe '#format' do
    it 'writes the source files with absolute paths' do
      formatter.format(result)

      expect(File.readlines(report_path, chomp: true).first)
        .to eq("SF:#{source_path}")
    end
  end
end
