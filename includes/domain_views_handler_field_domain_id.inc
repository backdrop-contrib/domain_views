<?php
/**
 * @file
 * Interface between domain_views.module and views.module.
 *
 * @ingroup domain_views
 */

/**
 * Field handler to provide simple renderer that allows linking to a domain.
 *
 * @ingroup domain_views
 */
class domain_views_handler_field_domain_id extends views_handler_field {

  function option_definition() {
    $options = parent::option_definition();
    $options['display_method'] = array('default' => 'domain_id');
    $options['link_option'] = array('default' => 'none');
    return $options;
  }

  /**
   * Provide link to default domain option
   */
  function options_form(&$form, &$form_state) {
    parent::options_form($form, $form_state);

    // Added for backward compatibility with older versions. These options are
    // only set on views saved before 'link_option' replaced them.
    if (!empty($this->options['link_to_domain_id']) || !empty($this->options['link_to_sitename'])) {
      $this->options['link_option'] = 'link_to_domain';

      // Unset old options
      $form['link_to_domain_id'] = array(
        '#type' => 'value',
        '#value' => FALSE,
      );
      $form['link_to_sitename'] = array(
        '#type' => 'value',
        '#value' => FALSE,
      );
    }

    $form['display_method'] = array(
      '#title' => t('Display as'),
      '#type' => 'select',
      '#options' => array(
        'domain_id' => t('Domain ID'),
        'sitename' => t('Site Name'),
        'subdomain' => t('Subdomain'),
      ),
      '#default_value' => ($this->options['display_method']) ? $this->options['display_method'] : 'domain_id',
    );

    $form['link_option'] = array(
      '#title' => t('Link options'),
      '#type' => 'select',
      '#options' => array(
        'none' => t('No link'),
        'link_to_domain' => t('Link this field to its domain'),
      ),
      '#default_value' => ($this->options['link_option']) ? $this->options['link_option'] : 'none',
    );
  }


  /**
   * Overrides views_handler_field::render().
   *
   * The field's own column holds the domain ID on every table that uses this
   * handler ({domain}.domain_id, {domain_editor}.domain_id and
   * {domain_access}.gid), so no additional fields are needed.
   */
  function render($values) {
    $domain_id = $values->{$this->field_alias};
    $domain = domain_lookup($domain_id);
    // domain_lookup() returns -1 when no domain matches, for example for a
    // person with no domain assigned (NULL from the LEFT JOIN).
    if (empty($domain) || !is_array($domain)) {
      return;
    }

    switch ($this->options['display_method']) {
      case 'sitename':
        $text = $domain['sitename'];
        break;
      case 'subdomain':
        $text = $domain['subdomain'];
        break;
      default:
        $text = $domain_id;
        break;
    }

    switch ($this->options['link_option']) {
      case 'link_to_domain':
        $path = $domain['path'];
        break;
      default:
        $path = NULL;
        break;
    }

    if ($path) {
      return l($text, $path);
    }
    else {
      return check_plain($text);
    }
  }
}
