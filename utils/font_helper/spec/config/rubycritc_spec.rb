# frozen_string_literal: true

require 'spec_helper'
require 'rake'

describe 'config/rubycritc.rb' do # rubocop:disable RSpec/DescribeClass
  let(:config_path) { File.expand_path('../../config/rubycritc.rb', __dir__) }

  around do |example|
    application = Rake.application
    Rake.application = Rake::Application.new
    example.run
  ensure
    Rake.application = application
  end

  # Coverage only counts the last load of a file, so the longest path goes last
  context 'when rubycritic is not available' do
    before do
      # the file is loaded at the top level, so its require is called on main,
      # as are the ones of files lazily loaded by rspec
      main = TOPLEVEL_BINDING.receiver

      allow(main).to receive(:require).and_call_original
      allow(main)
        .to receive(:require)
        .with('rubycritic/rake_task')
        .and_raise(LoadError)
    end

    it 'does not fail nor define the task' do
      load config_path

      expect(Rake::Task).not_to be_task_defined('rubycritic')
    end
  end

  context 'when rubycritic is available' do
    it 'defines the rubycritic task' do
      load config_path

      expect(Rake::Task).to be_task_defined('rubycritic')
    end
  end
end
