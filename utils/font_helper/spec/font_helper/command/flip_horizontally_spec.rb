# frozen_string_literal: true

require 'spec_helper'

describe FontHelper::Command::FlipHorizontally do
  subject(:command) { described_class.new(script, code) }

  let(:font) { FontHelper::FontLoader.load(font_path) }
  let(:font_path) { 'spec/support/fixtures/font_simplified.txt' }

  let(:context)    { FontHelper::ScriptContext.new(font:) }
  let(:script)     { FontHelper::Script.new(SecureRandom.hex(32), context:) }

  let(:expected_character) { FontHelper::ImageReader.read(code, sample_path) }
  let(:sample_path) { "spec/support/fixtures/horizontal_flipped_images/#{code}.pbm" }

  describe '#run' do
    (48..58).each do |character_code|
      context "with the character #{character_code}" do
        let(:code) { character_code }

        it 'mirrors the columns of the character' do
          command.run
          # flipping keeps the empty columns, which are only trimmed on writing
          font.character(code).trim

          expect(font.character(code).binary).to eq(expected_character.binary)
        end
      end
    end
  end
end
